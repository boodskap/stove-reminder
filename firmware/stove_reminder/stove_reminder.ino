// Stove reminder: Seeed XIAO nRF52840 + Wio-SX1262 + an AMG8833 heat sensor, a buzzer and a button.
// It looks at the stove from the side, at a distance, and beeps when the stove has been hot for long
// and nobody has pressed the button. It only reminds: it cannot turn the stove off. Sleeping, radio,
// LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include "heat_sensor.h"
#include "sensor_node.h"
#include "stove_watch.h"

// The buzzer board's signal pin and the button share D0. The buzzer board has to be one that sounds
// while its signal is LOW. The button connects D0 to GND, so it sounds the buzzer while it is held.
// D0 is never driven HIGH: that would short it out through a pressed button.
constexpr uint8_t PIN_BUZZER_AND_BUTTON = D0;
constexpr uint8_t PIN_CLOCK = D6, PIN_DATA = D7;  // SCL and SDA of the heat sensor

HeatSensor sensor(PIN_CLOCK, PIN_DATA);
stove::Watch watch;
stove::Reminder reminder;
stove::Health health;
bool lookedOnce = false, lastLookGood = false;
bool wasDown = false;                              // the button, half a second ago
bool faultBeeped = false;
uint32_t faultBeepAt = 0;
bool measuredLeftOn = false, measuredFault = false;  // what the report that is on its way says
bool toldLeftOn = false, toldFault = false;          // what the last report that arrived said

void quiet() { pinMode(PIN_BUZZER_AND_BUTTON, INPUT_PULLUP); }

void beep(int times, uint32_t ms) {
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(150);
    digitalWrite(PIN_BUZZER_AND_BUTTON, LOW);
    pinMode(PIN_BUZZER_AND_BUTTON, OUTPUT);
    delay(ms);
    quiet();
  }
}

uint32_t delayMs() { return setting(sensorlink::kAlarmDelayMin) * stove::kMinute; }

void look() {
  const bool wasHot = watch.hot();
  HeatPicture picture;
  lastLookGood = sensor.look(picture);
  lookedOnce = true;
  if (lastLookGood) {
    health.answered(picture.ownC);
    watch.saw(picture.hottestC, setting(sensorlink::kThreshold), delayMs(), millis());
  } else {
    health.missed();
    watch.missed(delayMs(), millis());
  }
  // Somebody has just lit the stove, so somebody is there to hear that the battery wants charging.
  if (!wasHot && watch.hot() && setting(sensorlink::kBuzzer) && readBatteryMv() < BATTERY_SAVE_MV) beep(1, 1000);
}

// Two beeps: it sees heat, and the time starts again. One: it sees none. Five: it needs checking.
void answerButton() {
  watch.pressed();
  look();
  watch.pressed();
  beep(health.fault() || !lastLookGood ? 5 : watch.hot() ? 2 : 1, 100);
}

void remind() {
  const uint32_t now = millis();
  const bool aloud = setting(sensorlink::kBuzzer);
  if (reminder.due(watch.leftOn(), now) && aloud) beep(6, 250);
  if (!health.fault()) {
    faultBeeped = false;
  } else if (!faultBeeped || now - faultBeepAt >= 60 * stove::kMinute) {
    faultBeeped = true;
    faultBeepAt = now;
    if (aloud) beep(5, 100);
  }
}

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  quiet();
  sensor.begin();
  beep(1, 60);  // the buzzer works
}

// Asked twice a second while the sensor sleeps.
bool reportNow() {
  const bool down = digitalRead(PIN_BUZZER_AND_BUTTON) == LOW;
  if (down && !wasDown) answerButton();
  else if (watch.due(millis())) look();
  wasDown = down;
  remind();
  return watch.leftOn() != toldLeftOn || health.fault() != toldFault;
}

void measure(sensorlink::Report& report, float) {
  if (!lookedOnce || watch.due(millis())) look();
  measuredLeftOn = watch.leftOn();
  measuredFault = health.fault();
  report.values.add(sensorlink::kLeftOn, measuredLeftOn);
  if (lastLookGood) report.values.add(sensorlink::kTemperature, lroundf(watch.hottestC() * 10));
  report.values.add(sensorlink::kRunning, watch.hot());
  report.values.add(sensorlink::kRunTime, watch.onMinutes());
  report.values.add(sensorlink::kSensorFault, measuredFault);
}

void reported(bool delivered) {
  if (!delivered) return;
  toldLeftOn = measuredLeftOn;
  toldFault = measuredFault;
}

void setup() { beginNode(); }
void loop() { runNode(); }
