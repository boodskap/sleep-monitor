// Sleep monitor: Seeed XIAO nRF52840 + Wio-SX1262, listening to a Seeed MR60BHA2 radar kit.
//
// UNCERTIFIED PROOF OF CONCEPT, NOT A MEDICAL DEVICE. It must not watch over a baby or an ill person,
// and it can't notice breathing problems. It has no alarm for breathing or pulse, on purpose.
//
// The radar talks all the time, so a task of its own listens to it, also while the radio is busy.
// Radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include "radar_reader.h"
#include "sleep_watch.h"
#include "sensor_node.h"

constexpr uint8_t PIN_FROM_RADAR = D7;  // Serial1's receiving pin. Its sending pin, D6, stays unconnected

radar::Reader reader;
sleep_watch::Watch watch;
volatile bool chargerOn = false;

// What was last seen. It stands above the first function, because the Arduino IDE declares them all there.
struct News {
  bool inBed, fault, mainsOn;
};

bool chargerGives5V() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

// ---------- The task that listens ----------

void listenTick() {
  static uint32_t lookedAt = 0, chargerAt = 0;
  const uint32_t now = millis();
  while (Serial1.available()) {
    if (!reader.take(Serial1.read())) continue;
    taskENTER_CRITICAL();
    watch.take(reader, now, BED_REACH_CM);
    taskEXIT_CRITICAL();
  }
  if (now - lookedAt < 1000) return;
  lookedAt = now;
  int32_t holdMin = setting(sensorlink::kHoldMin);
  if (!sensorlink::settingInRange(sensorlink::kHoldMin, holdMin)) holdMin = 10;
  taskENTER_CRITICAL();
  watch.look(now, holdMin * 60000UL, RADAR_SILENT_MS);
  taskEXIT_CRITICAL();
  // A power cut counts when it lasts for three seconds
  if (chargerGives5V()) chargerAt = now, chargerOn = true;
  else if (now - chargerAt >= 3000) chargerOn = false;
}

// The serial port keeps only 64 bytes, which fill up in 5.5 ms.
void listenTask() {
  listenTick();
  delay(2);
}

// ---------- What sensor_node.h asks for ----------

News told = {}, measured = {};
bool everTold = false;

News latest() {
  taskENTER_CRITICAL();
  const News now = {watch.inBed(), watch.silent(), chargerOn};
  taskEXIT_CRITICAL();
  return now;
}

void prepareSensor() {
  digitalWrite(PIN_CHARGING_CURRENT, LOW);  // charge with 100 mA and not 50
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  Serial1.begin(RADAR_BAUD);
  pinMode(PIN_FROM_RADAR, INPUT_PULLUP);  // quiet if the wire is off
}

// Asked every second while the radio sleeps.
bool reportNow() {
  if (!everTold) return false;
  const News now = latest();
  return now.inBed != told.inBed || now.fault != told.fault || now.mainsOn != told.mainsOn;
}

void measure(sensorlink::Report& report, float) {
  measured = latest();
  taskENTER_CRITICAL();
  const sleep_watch::Rates rates = watch.takeRates();
  taskEXIT_CRITICAL();
  // Left out rather than guessed: with a silent radar nobody knows whether the bed is empty.
  if (!measured.fault) report.values.add(sensorlink::kInBed, measured.inBed);
  if (rates.breathing > 0) report.values.add(sensorlink::kBreathing, lroundf(rates.breathing * 10));
  if (rates.pulse > 0) report.values.add(sensorlink::kPulse, lroundf(rates.pulse));
  report.values.add(sensorlink::kSensorFault, measured.fault);
  report.values.add(sensorlink::kMainsOn, measured.mainsOn);
}

void reported(bool delivered) {
  if (!delivered) return;
  told = measured;
  everTold = true;
}

void setup() {
  chargerOn = chargerGives5V();
  beginNode();
  watch.begin(millis());
  Scheduler.startLoop(listenTask, 1024, TASK_PRIO_NORMAL, "listen");
}

void loop() { runNode(); }
