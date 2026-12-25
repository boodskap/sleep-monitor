// Reads the messages of Seeed's MR60BHA2 radar module, one byte at a time. It only listens.
//
// A message is: 01, number (2 bytes), length of the data (2), type (2), check of these 7, data, check of the data.
// Numbers in the head have their high byte first. Numbers in the data have their low byte first.
// The format was taken from Seeed's own library (MIT license): https://github.com/Love4yzp/Seeed-mmWave-library
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace radar {

enum Type : uint16_t {
  kPhases = 0x0A13,      // the movement of the chest: three floats
  kBreathRate = 0x0A14,  // float, breaths a minute
  kHeartRate = 0x0A15,   // float, beats a minute
  kDistance = 0x0A16,    // 1 or 0 for "valid", then a float in cm
  kSomebody = 0x0F09,    // 1 or 0
};

class Reader {
 public:
  // Takes the next byte. True when it completes a message whose checks are right.
  bool take(uint8_t b) {
    if (count_ < kHead) {
      head_[count_++] = b;
      while (count_ > 0 && !couldBeHead()) dropFirst();
      if (count_ == kHead) left_ = head_[3] << 8 | head_[4], kept_ = 0, check_ = 0xFF;
      return false;
    }
    if (left_ > 0) {
      left_--;
      check_ ^= b;
      if (kept_ < sizeof(data_)) data_[kept_++] = b;
      return false;
    }
    count_ = 0;
    return b == check_;
  }

  // These are about the last complete message, until the next byte is taken.
  uint16_t type() const { return head_[5] << 8 | head_[6]; }
  bool has(size_t bytes) const { return kept_ >= bytes; }
  uint8_t byteAt(size_t at) const { return data_[at]; }
  uint32_t numberAt(size_t at) const {
    return static_cast<uint32_t>(data_[at + 3]) << 24 | static_cast<uint32_t>(data_[at + 2]) << 16 | data_[at + 1] << 8 | data_[at];
  }
  float floatAt(size_t at) const {
    const uint32_t bits = numberAt(at);
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
  }

 private:
  static constexpr size_t kHead = 8;
  static constexpr uint16_t kLongest = 2048;  // the lists of moving points are long, and nothing else is

  bool couldBeHead() const {
    if (head_[0] != 0x01) return false;
    if (count_ >= 5 && (head_[3] << 8 | head_[4]) > kLongest) return false;
    if (count_ < kHead) return true;
    uint8_t check = 0xFF;
    for (size_t i = 0; i < kHead - 1; i++) check ^= head_[i];
    return check == head_[kHead - 1];
  }
  void dropFirst() { memmove(head_, head_ + 1, --count_); }

  uint8_t head_[kHead] = {}, data_[16] = {};  // longer data is checked but not kept
  size_t count_ = 0, kept_ = 0;
  uint16_t left_ = 0;
  uint8_t check_ = 0;
};

}  // namespace radar
