// Decides whether the stove is on, and for how long, from the hottest spot that the heat sensor sees.
// Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace stove {

constexpr uint32_t kMinute = 60000;
constexpr uint32_t kLookIdle = 2 * kMinute;  // how often to look while the stove is cold
constexpr uint32_t kLookHot = kMinute;       // and while it is hot
constexpr uint32_t kGoneFor = 5 * kMinute;   // no heat for this long: the stove is off. Somebody who
                                             // stands in front of it for a moment does not count.
// The falls in ten minutes that count. Flames flicker, so a small fall only stops the clock.
constexpr float kFallingC = 1.5f;      // perhaps switched off: this time is not counted
constexpr float kSwitchedOffC = 5.0f;  // switched off or turned down: the time starts again
constexpr float kOwnMaxC = 50;    // the unit itself is too hot for its battery
constexpr float kOwnFineC = 47;

class Watch {
 public:
  // A look at the stove: hottestC is the hottest of the 64 spots.
  void saw(float hottestC, float thresholdC, uint32_t delayMs, uint32_t now) {
    const uint32_t passed = now - lookedAt_;
    lookedAt_ = now;
    hottestC_ = hottestC;
    if (hottestC < thresholdC) {
      if (hot_ && now - hotAt_ >= kGoneFor) reset();
      return;
    }
    const bool seenBefore = hot_;
    hotAt_ = now;
    if (!hot_) {
      hot_ = true;
      looks_ = 0;
    }
    remember(hottestC);
    if (!seenBefore) return;
    // Switched off, but the pot is still hot. A flame that was only turned down soon keeps a new,
    // steady heat, and then the time goes on.
    if (fall() >= kSwitchedOffC) return pressed();
    if (fall() >= kFallingC) return;
    onMs_ += passed;
    if (onMs_ >= delayMs) leftOn_ = true;
  }

  // The sensor did not answer. A stove that was hot counts as hot, to be on the safe side.
  void missed(uint32_t delayMs, uint32_t now) {
    const uint32_t passed = now - lookedAt_;
    lookedAt_ = now;
    if (!hot_) return;
    hotAt_ = now;
    onMs_ += passed;
    if (onMs_ >= delayMs) leftOn_ = true;
  }

  // Somebody pressed the button or turned the stove down: they know that it is on.
  void pressed() {
    onMs_ = 0;
    leftOn_ = false;
  }

  bool hot() const { return hot_; }
  bool leftOn() const { return leftOn_; }
  float hottestC() const { return hottestC_; }
  uint32_t onMinutes() const { return onMs_ / kMinute; }
  bool due(uint32_t now) const { return now - lookedAt_ >= (hot_ ? kLookHot : kLookIdle); }

 private:
  static constexpr size_t kKept = 15, kMean = 5;

  void reset() {
    hot_ = leftOn_ = false;
    onMs_ = 0;
    looks_ = 0;
  }
  void remember(float c) {
    for (size_t i = kKept - 1; i > 0; i--) past_[i] = past_[i - 1];
    past_[0] = c;
    if (looks_ < kKept) looks_++;
  }
  // How much cooler the last five looks are than the five looks ten minutes before.
  float fall() const { return looks_ < kKept ? 0 : mean(kKept - kMean) - mean(0); }
  float mean(size_t from) const {
    float sum = 0;
    for (size_t i = from; i < from + kMean; i++) sum += past_[i];
    return sum / kMean;
  }

  bool hot_ = false, leftOn_ = false;
  float hottestC_ = 0;
  float past_[kKept] = {};  // the newest first
  size_t looks_ = 0;
  uint32_t lookedAt_ = 0, hotAt_ = 0, onMs_ = 0;
};

// When to beep: at once, every 5 minutes for the first hour, and then every 30 minutes for as long
// as it lasts.
class Reminder {
 public:
  bool due(bool leftOn, uint32_t now) {
    if (!leftOn) {
      was_ = false;
      return false;
    }
    if (!was_) {
      was_ = true;
      beeps_ = 0;
    } else if (now - last_ < (beeps_ <= 12 ? 5 : 30) * kMinute) {
      return false;
    }
    last_ = now;
    if (beeps_ < 255) beeps_++;
    return true;
  }

 private:
  bool was_ = false;
  uint8_t beeps_ = 0;
  uint32_t last_ = 0;
};

// Whether the unit itself needs attention: no answer from the sensor three times in a row, or a
// place that is too hot for its battery.
class Health {
 public:
  void answered(float ownC) {
    misses_ = 0;
    if (ownC >= kOwnMaxC) tooHot_ = true;
    if (ownC < kOwnFineC) tooHot_ = false;
  }
  void missed() {
    if (misses_ < 3) misses_++;
  }
  bool silent() const { return misses_ >= 3; }
  bool tooHot() const { return tooHot_; }
  bool fault() const { return silent() || tooHot_; }

 private:
  uint8_t misses_ = 0;
  bool tooHot_ = false;
};

}  // namespace stove
