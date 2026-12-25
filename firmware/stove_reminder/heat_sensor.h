// Reads a Panasonic Grid-EYE AMG8833 board: 8 x 8 spots, each about 7.5 degrees wide. The radio uses
// the XIAO's I2C pins, so this speaks I2C on two others, slowly and in plain code. The sensor stays
// connected to 3V3 and is put to sleep between looks.
#pragma once
#include <Arduino.h>

struct HeatPicture {
  float hottestC;  // the hottest spot. The sensor cannot tell more than about 80 °C
  float ownC;      // the sensor's own temperature, which is that of the unit
};

class HeatSensor {
 public:
  HeatSensor(uint8_t clock, uint8_t data) : clock_(clock), data_(data) {}

  void begin() {
    release(clock_);
    release(data_);
    // If the program was started again in the middle of an answer, this lets the sensor finish it.
    for (int i = 0; i < 9; i++) {
      low(clock_);
      release(clock_);
    }
    stop();
    sleep();
  }

  // Takes about 2.7 seconds, nearly all of it asleep.
  bool look(HeatPicture& out) {
    for (int attempt = 0; attempt < 2; attempt++) {
      const bool good = wake() && average(out);
      sleep();
      if (good) return true;
      address_ = address_ == 0x69 ? 0x68 : 0x69;  // boards differ in this
    }
    return false;
  }

 private:
  static constexpr uint8_t kPower = 0x00, kReset = 0x01, kFrameRate = 0x02, kOwn = 0x0E, kSpots = 0x80;
  static constexpr uint32_t kWarmUpMs = 2000;  // every look has the same, so that looks compare well
  static constexpr int kFrames = 5;

  // The order and the waits are those of Panasonic's reference specification.
  bool wake() {
    if (!set(kPower, 0x00)) return false;
    delay(50);
    if (!set(kReset, 0x3F)) return false;
    delay(2);
    if (!set(kReset, 0x30) || !set(kFrameRate, 0x00)) return false;  // ten pictures a second
    delay(kWarmUpMs);
    return true;
  }
  void sleep() { set(kPower, 0x10); }

  // The mean of a few pictures, because a single one is noisy.
  bool average(HeatPicture& out) {
    int32_t sum[64] = {};
    int32_t own = 0;
    bool differ = false;
    for (int frame = 0; frame < kFrames; frame++) {
      if (frame > 0) delay(110);
      uint8_t bytes[128];
      if (!get(kOwn, bytes, 2)) return false;
      const int value = bytes[0] | (bytes[1] & 0x07) << 8;
      own += bytes[1] & 0x08 ? -value : value;  // a sign and a size, in steps of 1/16 °C
      if (!get(kSpots, bytes, sizeof(bytes))) return false;
      for (int i = 0; i < 64; i++) {
        int spot = bytes[2 * i] | (bytes[2 * i + 1] & 0x0F) << 8;  // two's complement, 1/4 °C
        if (spot & 0x800) spot -= 0x1000;
        sum[i] += spot;
        if (sum[i] != sum[0]) differ = true;
      }
    }
    // Real pictures always differ a little from spot to spot. A broken wire gives 64 equal ones.
    if (!differ) return false;
    int32_t most = sum[0];
    for (const int32_t s : sum) if (s > most) most = s;
    out.hottestC = most / (4.0f * kFrames);
    out.ownC = own / (16.0f * kFrames);
    return out.hottestC > -30 && out.hottestC < 300 && out.ownC > -30 && out.ownC < 110;
  }

  // ---------- Registers ----------

  bool set(uint8_t reg, uint8_t value) {
    start();
    const bool good = write(address_ << 1) && write(reg) && write(value);
    stop();
    return good;
  }
  bool get(uint8_t reg, uint8_t* into, size_t count) {
    start();
    if (!write(address_ << 1) || !write(reg)) return stop(), false;
    start();
    if (!write(address_ << 1 | 1)) return stop(), false;
    for (size_t i = 0; i < count; i++) into[i] = readByte(i + 1 < count);
    stop();
    return true;
  }

  // ---------- I2C: a wire is pulled to 0 V, or let go ----------

  void low(uint8_t pin) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    delayMicroseconds(4);
  }
  void release(uint8_t pin) {
    pinMode(pin, INPUT_PULLUP);
    delayMicroseconds(4);
    // The sensor may hold the clock for a moment
    if (pin == clock_) for (int i = 0; i < 250 && digitalRead(clock_) == LOW; i++) delayMicroseconds(4);
  }
  void start() {
    release(data_);
    release(clock_);
    low(data_);
    low(clock_);
  }
  void stop() {
    low(data_);
    release(clock_);
    release(data_);
  }
  bool readBit() {
    release(data_);
    release(clock_);
    const bool bit = digitalRead(data_) == HIGH;
    low(clock_);
    return bit;
  }
  void writeBit(bool bit) {
    if (bit) release(data_);
    else low(data_);
    release(clock_);
    low(clock_);
  }
  // Returns whether the chip acknowledged it.
  bool write(uint8_t byte) {
    for (int i = 7; i >= 0; i--) writeBit(byte >> i & 1);
    return !readBit();
  }
  uint8_t readByte(bool more) {
    uint8_t byte = 0;
    for (int i = 0; i < 8; i++) byte = byte << 1 | readBit();
    writeBit(!more);
    return byte;
  }

  uint8_t clock_, data_;
  uint8_t address_ = 0x69;
};
