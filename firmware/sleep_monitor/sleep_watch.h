// Makes "in bed", a usual breathing rate and a usual pulse out of the radar's messages.
//
// NOT A MEDICAL DEVICE. The rates are middle values over minutes. A rate that is missing says nothing
// about the person: the radar loses people who turn over, sit up or lie out of its beam. So this never
// reports a rate of 0, and it has no alarm for breathing or pulse. Please keep it that way.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "radar_reader.h"

namespace sleep_watch {

constexpr uint32_t kFreshMs = 5000;       // a message older than this no longer counts
constexpr uint16_t kSettleS = 120;        // seconds of somebody near before it is "in bed"
constexpr uint16_t kSteadyS = 60;         // the radar needs about a minute before its rates mean anything
constexpr uint16_t kLeastSamples = 30;    // seconds with a rate, for a middle value

// Counts how often each rate came, to find the middle one. Rates outside its range are left out as errors.
template <int kLowest, int kHighest, int kStepsPerOne>
class Middle {
 public:
  void add(float rate) {
    if (!(rate >= kLowest && rate <= kHighest)) return;  // also leaves out what is not a number
    counts_[static_cast<int>((rate - kLowest) * kStepsPerOne + 0.5f)]++;
    total_++;
  }
  void forget() { memset(counts_, 0, sizeof(counts_)), total_ = 0; }
  // 0: too few
  float value() const {
    if (total_ < kLeastSamples) return 0;
    uint32_t sum = 0;
    int i = 0;
    while ((sum += counts_[i]) * 2 < total_) i++;
    return kLowest + static_cast<float>(i) / kStepsPerOne;
  }

 private:
  uint16_t counts_[(kHighest - kLowest) * kStepsPerOne + 1] = {};
  uint32_t total_ = 0;
};

struct Rates {
  float breathing, pulse;  // 0: not known
};

class Watch {
 public:
  void begin(uint32_t now) { heardAt_ = now; }

  // Takes a message that the radar has sent.
  void take(const radar::Reader& r, uint32_t now, float reachCm) {
    heardAt_ = now;
    silent_ = false;
    switch (r.type()) {
      case radar::kDistance:
        if (!r.has(8) || r.numberAt(0) == 0) break;
        if (r.floatAt(4) > 0 && r.floatAt(4) <= reachCm) near_.set(1, now);
        else near_.set(0, now);
        break;
      case radar::kBreathRate: if (r.has(4)) breath_.set(r.floatAt(0), now); break;
      case radar::kHeartRate: if (r.has(4)) heart_.set(r.floatAt(0), now); break;
      default: break;
    }
  }

  // Once a second.
  void look(uint32_t now, uint32_t holdMs, uint32_t silentMs) {
    if (now - heardAt_ >= silentMs) silent_ = true;
    if (silent_) {
      inBed_ = false;
      score_ = steady_ = 0;
      return;
    }
    const bool somebody = near_.fresh(now) && near_.value > 0;
    if (somebody) {
      seenAt_ = now;
      if (score_ < kSettleS) score_++;
      if (steady_ < kSteadyS) steady_++;
    } else {
      if (score_ > 0) score_--;
      steady_ = 0;
    }
    if (!inBed_ && score_ >= kSettleS) inBed_ = true;
    if (inBed_ && now - seenAt_ >= holdMs) inBed_ = false, score_ = 0;
    if (steady_ < kSteadyS) return;
    if (breath_.fresh(now)) breaths_.add(breath_.value);
    if (heart_.fresh(now)) beats_.add(heart_.value);
  }

  // The middle values since the last call.
  Rates takeRates() {
    const Rates rates = {inBed_ ? breaths_.value() : 0, inBed_ ? beats_.value() : 0};
    breaths_.forget();
    beats_.forget();
    return rates;
  }
  bool inBed() const { return inBed_; }
  bool silent() const { return silent_; }  // the radar has sent nothing for long

 private:
  struct Latest {
    float value = 0;
    uint32_t at = 0;
    bool ever = false;
    void set(float v, uint32_t now) { value = v, at = now, ever = true; }
    bool fresh(uint32_t now) {
      if (ever && now - at >= kFreshMs) ever = false;
      return ever;
    }
  };
  Latest near_, breath_, heart_;
  Middle<4, 40, 2> breaths_;
  Middle<30, 200, 1> beats_;
  uint32_t heardAt_ = 0, seenAt_ = 0;
  uint16_t score_ = 0, steady_ = 0;
  bool inBed_ = false, silent_ = false;
};

}  // namespace sleep_watch
