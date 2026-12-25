// Runs the sketch itself against a pretend stove, heat sensor, buzzer, button and radio: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <vector>

#include "stove_reminder.ino"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;
int32_t fakeBuzzer = 1;

// ---------- A pretend AMG8833 ----------

struct Chip {
  uint8_t address = 0x69;
  bool connected = true;
  std::function<float(uint32_t)> heat = [](uint32_t) { return 30.0f; };  // the hottest spot
  float own = 31;

  bool awake = true;          // as after power-up
  uint32_t awakeSince = 0, awakeMs = 0;
  bool scl = true, sda = true, driveLow = false;
  enum { kIdle, kAddress, kRegister, kWrite, kRead } state = kIdle;
  int bits = 0;
  uint8_t shift = 0, reg = 0;
  bool mine = false, acking = false, masterAck = false;

  uint8_t readRegister(uint8_t r) const {
    if (!awake) return 0;
    if (r == 0x0E || r == 0x0F) {
      const int raw = own < 0 ? 0x800 | lroundf(-own * 16) : lroundf(own * 16);
      return r == 0x0E ? raw & 0xFF : raw >> 8;
    }
    if (r >= 0x80) {
      const int spot = (r - 0x80) / 2;
      float c = spot == 27 ? heat(fakeMs) : 24 + spot % 7 * 0.5f;
      if (c > 80) c = 80;
      const int raw = lroundf(c * 4) & 0xFFF;
      return r & 1 ? raw >> 8 : raw & 0xFF;
    }
    return 0;
  }
  void writeRegister(uint8_t r, uint8_t v) {
    if (r != 0) return;
    const bool on = v == 0x00;
    if (on && !awake) awakeSince = fakeMs;
    if (!on && awake) awakeMs += fakeMs - awakeSince;
    awake = on;
  }
  void edge(bool newScl, bool newSda) {
    if (scl && newScl && sda != newSda) {  // start or stop
      state = newSda ? kIdle : kAddress;
      bits = 0; shift = 0; acking = false; driveLow = false;
    } else if (!scl && newScl) {  // rising clock: a bit is taken
      if (state == kRead && !acking) bits++;
      else if (state == kRead && acking) masterAck = !newSda;
      else if (state != kIdle && !acking) { shift = shift << 1 | newSda; bits++; }
    } else if (scl && !newScl) {  // falling clock: the wire may change
      fall();
    }
    scl = newScl;
    sda = newSda;
  }
  void fall() {
    if (state == kIdle) return;
    if (state == kRead) {
      if (acking) {
        acking = false;
        if (!masterAck) { state = kIdle; driveLow = false; return; }
        bits = 0;
        reg++;
        shift = readRegister(reg);
      } else if (bits == 8) {
        acking = true;
        driveLow = false;
        return;
      }
      driveLow = !(shift >> (7 - bits) & 1);
      return;
    }
    if (acking) {
      acking = false; driveLow = false; bits = 0;
      if (state == kAddress) {
        if (shift & 1) { state = kRead; shift = readRegister(reg); driveLow = !(shift >> 7 & 1); return; }
        state = kRegister;
      } else if (state == kRegister) {
        state = kWrite;
      }
      shift = 0;
      return;
    }
    if (bits < 8) return;
    if (state == kAddress && (!connected || shift >> 1 != address)) { state = kIdle; return; }
    if (state == kRegister) reg = shift;
    if (state == kWrite) writeRegister(reg++, shift);
    acking = true;
    driveLow = true;
  }
};
static Chip chip;

// ---------- Pins ----------

static uint8_t modes[8], levels[8];
static bool down = false;      // somebody holds the button
static int beeps = 0;          // sounds made by the program
static bool sounding = false;
static bool pulledLow(uint8_t pin) { return modes[pin] == OUTPUT && levels[pin] == LOW; }

static void settle() {
  CHECK(!(modes[D0] == OUTPUT && levels[D0] == HIGH));  // would short out through the button
  CHECK(!(modes[D6] == OUTPUT && levels[D6] == HIGH) && !(modes[D7] == OUTPUT && levels[D7] == HIGH));
  const bool now = pulledLow(D0);
  if (now && !sounding) beeps++;
  sounding = now;
  chip.edge(!pulledLow(D6), !pulledLow(D7) && !chip.driveLow);
}
void delay(uint32_t ms) { fakeMs += ms; }
void pinMode(uint8_t pin, uint8_t mode) { modes[pin] = mode; settle(); }
void digitalWrite(uint8_t pin, uint8_t level) { levels[pin] = level; settle(); }
int digitalRead(uint8_t pin) {
  if (pin == D0) return pulledLow(D0) || down ? LOW : HIGH;
  if (pin == D7) return pulledLow(D7) || chip.driveLow ? LOW : HIGH;
  return pulledLow(pin) ? LOW : HIGH;
}

// ---------- The radio ----------

struct Told { int leftOn, temperature, running, minutes, fault; uint32_t at; };
static std::vector<Told> heard;
static bool listening = true;
static uint32_t roundAt = 0;

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  using namespace sensorlink;
  if (listening) heard.push_back({r.values.get(kLeftOn, -1), r.values.get(kTemperature, -999), r.values.get(kRunning, -1), r.values.get(kRunTime, -1), r.values.get(kSensorFault, -1), fakeMs});
  reported(listening);
  roundAt = millis();
}
static void minutes(float m) {
  const uint32_t start = fakeMs, length = m * 60000;
  while (fakeMs - start < length) {
    if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 1800000) round();
    delay(SLEEP_STEP_MS);
  }
}
static void press() {
  down = true;
  minutes(0.01f);
  down = false;
  minutes(0.01f);
}
static void forget() { heard.clear(); beeps = 0; }

// Changes from picture to picture, but not while one is being read
static float noise(float size) {
  static uint32_t at = 0;
  static float now = 0;
  if (at != fakeMs) now = std::rand() / (RAND_MAX / 2.0f) - 1;
  at = fakeMs;
  return size * now;
}
static uint32_t t0 = 0;
static void burn(std::function<float(float)> heatAtMinute) {
  t0 = fakeMs;
  chip.heat = [heatAtMinute](uint32_t now) { return heatAtMinute((now - t0) / 60000.0f); };
}
static void cold() { burn([](float) { return 30.0f; }); minutes(20); forget(); }
static float warmUp(float m) { return 30 + 45 * (1 - expf(-m / 4)); }  // a pot on a flame

int main() {
  setup();
  CHECK(beeps == 1);
  round();
  CHECK(heard.size() == 1 && heard[0].leftOn == 0 && heard[0].temperature == 300 && heard[0].running == 0 && heard[0].minutes == 0 && heard[0].fault == 0);
  CHECK(!chip.awake);

  // A cold day in the kitchen: silent, and the sensor sleeps nearly all the time
  forget();
  chip.awakeMs = 0;
  minutes(24 * 60);
  CHECK(beeps == 0 && heard.size() >= 47 && heard.size() <= 49);
  std::printf("Cold stove: the sensor is awake for %u s a day\n", chip.awakeMs / 1000);
  CHECK(chip.awakeMs < 2000000);

  // Tea: twelve minutes of flame, then a pot that cools
  burn([](float m) { return m < 12 ? warmUp(m) : 30 + 43 * expf(-(m - 12) / 25); });
  minutes(90);
  CHECK(beeps == 0);
  for (const Told& t : heard) CHECK(t.leftOn == 0);

  // Below freezing works too
  burn([](float) { return -5.25f; }); chip.own = -3.5f;
  minutes(20); round();
  CHECK(heard.back().temperature == 240 + 30);  // the warmest of the other spots
  CHECK(heard.back().fault == 0);
  chip.own = 31;

  // Forgotten: reminded about 30 minutes after it got hot, and told at once
  cold();
  burn(warmUp);
  minutes(27);
  CHECK(beeps == 0);
  minutes(9);
  CHECK(beeps == 6);
  CHECK(heard.back().leftOn == 1 && heard.back().running == 1 && heard.back().minutes >= 30);
  std::printf("Forgotten: told %.1f minutes after it was lit\n", (heard.back().at - t0) / 60000.0);
  minutes(60);
  CHECK(beeps >= 6 * 12 && beeps <= 6 * 14);
  // It goes on every half hour
  forget();
  minutes(120);
  CHECK(beeps >= 6 * 3 && beeps <= 6 * 5);
  // Switched off at last: the reminders stop while the pot is still hot
  forget();
  burn([](float m) { return 30 + 45 * expf(-m / 25); });
  minutes(10);
  CHECK(chip.heat(fakeMs) > 42 && heard.back().leftOn == 0);
  forget();
  minutes(120);
  CHECK(beeps == 0);

  // The button: two beeps, and 30 more minutes
  cold();
  burn(warmUp);
  minutes(20);
  press();
  CHECK(beeps == 2);
  forget();
  minutes(28);
  CHECK(beeps == 0);
  minutes(4);
  CHECK(beeps == 6 && heard.back().leftOn == 1);
  forget();
  press();
  minutes(0.2f);
  CHECK(beeps == 2 && heard.back().leftOn == 0);
  // Holding it does not count again and again
  forget();
  down = true; minutes(1); down = false;
  CHECK(beeps == 2);
  // With a cold stove it answers once
  cold();
  press();
  CHECK(beeps == 1);

  // Somebody stands in front of it for three minutes: the time goes on
  cold();
  burn([](float m) { return m > 15 && m < 18 ? 34.0f : warmUp(m); });
  minutes(41);
  CHECK(heard.back().leftOn == 1);

  // Turned down after 20 minutes, and then forgotten on a low flame
  cold();
  burn([](float m) { return m < 20 ? warmUp(m) : 50 + 25 * expf(-(m - 20) / 3); });
  minutes(40);
  CHECK(heard.back().leftOn == 0);
  minutes(35);
  CHECK(heard.back().leftOn == 1);

  // A flame that flickers a lot is still found, if a little later
  for (int run = 0; run < 20; run++) {
    cold();
    burn([](float m) { return warmUp(m) - 10 + noise(4); });
    minutes(75);
    CHECK(heard.back().leftOn == 1);
  }

  // Hotter than the sensor can tell
  cold();
  burn([](float) { return 250.0f; });
  minutes(35);
  CHECK(heard.back().leftOn == 1 && heard.back().temperature == 800);

  // Nobody listens: it still beeps, and tells later
  cold();
  listening = false;
  burn(warmUp);
  minutes(40);
  CHECK(beeps >= 6 && heard.empty());
  listening = true;
  minutes(1);
  CHECK(!heard.empty() && heard.back().leftOn == 1);

  // Told not to beep: silent, but reported
  cold();
  fakeBuzzer = 0;
  burn(warmUp);
  minutes(40);
  CHECK(beeps == 0 && heard.back().leftOn == 1);
  fakeBuzzer = 1;

  // A low battery is heard once, when the stove is lit
  cold();
  fakeBatteryMv = 3500;
  burn(warmUp);
  minutes(10);
  CHECK(beeps == 1);
  fakeBatteryMv = 4000;

  // A wire comes loose while the stove is on: the fault is told, and the time goes on
  cold();
  burn(warmUp);
  minutes(10);
  chip.connected = false;
  minutes(5);
  CHECK(heard.back().fault == 1 && heard.back().temperature == -999 && beeps == 5);
  minutes(25);
  CHECK(heard.back().leftOn == 1);
  chip.connected = true;
  burn([](float) { return 30.0f; });
  minutes(10);
  CHECK(heard.back().fault == 0 && heard.back().leftOn == 0);

  // A board with the other address
  chip.address = 0x68;
  minutes(10);
  CHECK(!health.fault());
  round();
  CHECK(heard.back().temperature == 300);

  // Hung where it gets too hot itself
  cold();
  chip.own = 52;
  minutes(3);
  CHECK(heard.back().fault == 1 && beeps == 5);
  chip.own = 48;
  minutes(5);
  CHECK(heard.back().fault == 1);
  chip.own = 40;
  minutes(3);
  CHECK(heard.back().fault == 0);

  // The clock of the chip starts again at 0 after 49.7 days
  cold();
  fakeMs = 0xFFFFFFFFu - 10 * 60000u;
  roundAt = fakeMs;
  minutes(3);
  forget();
  burn(warmUp);
  minutes(28);
  CHECK(beeps == 0);
  minutes(8);
  CHECK(beeps == 6 && heard.back().leftOn == 1);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
