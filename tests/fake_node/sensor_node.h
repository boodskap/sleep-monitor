// Stands in for the shared sensor_node.h: settings, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

constexpr uint32_t NODE_WATCHDOG_S = 900;
constexpr uint8_t NODE_WATCHDOG_CHANNEL = 7;

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

extern int32_t fakeHold;
inline int32_t setting(uint8_t code) { return code == sensorlink::kHoldMin ? fakeHold : 0; }
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
