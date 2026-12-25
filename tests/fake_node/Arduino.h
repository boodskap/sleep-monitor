// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <deque>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, D7 = 7, PIN_CHARGING_CURRENT = 22 };
extern uint32_t fakeMs;
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t, uint8_t) {}

struct FakeSerial {
  std::deque<uint8_t> bytes;
  void begin(uint32_t) {}
  int available() { return static_cast<int>(bytes.size()); }
  int read() { const uint8_t b = bytes.front(); bytes.pop_front(); return b; }
};
extern FakeSerial Serial1;

#define taskENTER_CRITICAL() do {} while (0)
#define taskEXIT_CRITICAL() do {} while (0)
enum { TASK_PRIO_NORMAL = 2 };
struct FakeScheduler { void startLoop(void (*)(), uint32_t, uint32_t, const char*) {} };
extern FakeScheduler Scheduler;

struct FakePower { uint32_t USBREGSTATUS; };
extern FakePower fakePower;
#define NRF_POWER (&fakePower)
#define POWER_USBREGSTATUS_VBUSDETECT_Msk 1UL
