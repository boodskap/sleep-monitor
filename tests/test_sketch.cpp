// Runs the sketch itself against a pretend radar, charger and radio link: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "sleep_monitor.ino"

uint32_t fakeMs = 0;
FakePower fakePower = {1};
FakeWatchdog fakeWatchdog = {};
FakeScheduler Scheduler;
FakeSerial Serial1;
int32_t fakeHold = 10;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

// ---------- The pretend radar ----------

static bool radarOn = true, noisy = false, someone = false;
static float distanceCm = 100, breath = 14, heart = 60;

typedef std::vector<uint8_t> Bytes;
static void add(Bytes& to, const void* what, size_t size) {
  const uint8_t* p = static_cast<const uint8_t*>(what);
  to.insert(to.end(), p, p + size);
}
static Bytes message(uint16_t type, const Bytes& data) {
  static uint16_t number = 0;
  number++;
  Bytes m = {0x01, uint8_t(number >> 8), uint8_t(number), uint8_t(data.size() >> 8), uint8_t(data.size()), uint8_t(type >> 8), uint8_t(type)};
  uint8_t check = 0;
  for (uint8_t b : m) check ^= b;
  m.push_back(~check);
  check = 0;
  for (uint8_t b : data) check ^= b;
  add(m, data.data(), data.size());
  m.push_back(~check);
  return m;
}
static Bytes floats(std::vector<float> values) { Bytes b; for (float v : values) add(b, &v, 4); return b; }
static Bytes distance(uint32_t valid, float cm) { Bytes b; add(b, &valid, 4); add(b, &cm, 4); return b; }
static void send(const Bytes& m) { Serial1.bytes.insert(Serial1.bytes.end(), m.begin(), m.end()); }

// What the radar says in a second
static void radarSecond() {
  if (!radarOn) return;
  send(message(radar::kPhases, floats({0.1f, 0.2f, 0.3f})));
  send(message(0x0A04, Bytes(4 + 16 * 3, 0x01)));  // a long list that is full of 01, the first byte of a message
  if (noisy) for (int i = rand() % 40; i > 0; i--) Serial1.bytes.push_back(rand() % 3 ? rand() : 0x01);
  send(message(radar::kSomebody, {uint8_t(someone), 0}));
  send(message(radar::kDistance, distance(someone, someone ? distanceCm : 0)));
  send(message(radar::kBreathRate, floats({someone ? breath : 0})));
  send(message(radar::kHeartRate, floats({someone ? heart : 0})));
}

// ---------- The pretend radio link ----------

struct Told { int inBed, breathing, pulse, fault, mains; };
static std::vector<Told> heard;
static bool listening = true;
static uint32_t roundAt = 0;

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  using namespace sensorlink;
  if (listening) heard.push_back({r.values.get(kInBed, -1), r.values.get(kBreathing, -1), r.values.get(kPulse, -1), r.values.get(kSensorFault, -1), r.values.get(kMainsOn, -1)});
  reported(listening);
  roundAt = millis();
}
static void run(uint32_t seconds) {
  for (uint32_t s = 0; s < seconds; s++) {
    radarSecond();
    for (int i = 0; i < 10; i++) listenTick(), delay(100);
    // As sensor_node.h does: asks every second, waits 5 s between reports, and reports every five minutes
    if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 300000) round();
  }
}

int main() {
  constexpr uint32_t kMin = 60;
  setup();
  // The watchdog waits for both: the listening task, which feeds only its own channel, and the main program
  CHECK(fakeWatchdog.TASKS_START == 1 && fakeWatchdog.RREN == (1u << 0 | 1u << 7) && fakeWatchdog.CRV == 900u * 32768 - 1);
  listenTask();
  CHECK(fakeWatchdog.RR[0] == WDT_RR_RR_Reload && fakeWatchdog.RR[7] == 0);
  round();
  CHECK(heard.size() == 1 && heard[0].inBed == 0 && heard[0].breathing == -1 && heard[0].pulse == -1 && heard[0].fault == 0 && heard[0].mains == 1);

  // An empty bed: nothing but the regular report, and no rates
  heard.clear();
  run(20 * kMin);
  CHECK(heard.size() == 4);
  for (const Told& t : heard) CHECK(t.inBed == 0 && t.breathing == -1 && t.pulse == -1 && t.fault == 0);

  // Somebody sits down for a minute: not in bed
  heard.clear();
  someone = true; run(60); someone = false; run(3 * kMin);
  CHECK(!watch.inBed());

  // Lies down: told after two minutes, and then the middle rates
  heard.clear();
  someone = true; run(125);
  CHECK(watch.inBed() && heard.back().inBed == 1);
  run(10 * kMin);
  CHECK(heard.back().breathing == 140 && heard.back().pulse == 60);
  // A few wild readings don't move the middle value, and impossible ones are left out
  run(300 - (millis() - roundAt) / 1000 + 1);
  heard.clear();
  run(200); breath = 35; heart = 190; run(40); breath = 200; heart = 5; run(60);
  CHECK(heard.size() == 1 && heard[0].breathing == 140 && heard[0].pulse == 60);
  breath = NAN; heart = INFINITY; run(10 * kMin);
  CHECK(heard.back().inBed == 1 && heard.back().breathing == -1 && heard.back().pulse == -1);
  breath = 15.5f; heart = 57.4f; run(10 * kMin);
  CHECK(heard.back().breathing == 155 && heard.back().pulse == 57);

  // The radar loses the person for some minutes: still in bed, no news, no rates made up
  run(300 - (millis() - roundAt) / 1000 + 1);
  heard.clear();
  someone = false; run(8 * kMin);
  CHECK(heard.size() == 1 && heard[0].inBed == 1 && heard[0].breathing == -1);
  someone = true; run(3 * kMin);
  CHECK(watch.inBed());
  // Gone for longer than hold_min: told once
  run(300 - (millis() - roundAt) / 1000 + 1);
  heard.clear();
  someone = false; run(9 * kMin);
  CHECK(watch.inBed());
  run(75);
  CHECK(!watch.inBed() && heard.back().inBed == 0 && heard.size() <= 3);

  // Somebody else walks about at 3 m: not in bed
  someone = true; distanceCm = 300; run(10 * kMin);
  CHECK(!watch.inBed());
  distanceCm = 100;

  // Noise on the wire: messages still get through, and nothing nonsensical does
  noisy = true; breath = 12; heart = 52; run(20 * kMin);
  CHECK(watch.inBed() && heard.back().breathing == 120 && heard.back().pulse == 52 && heard.back().fault == 0);
  noisy = false;

  // The radar goes silent: a fault after five minutes, and no word about the bed
  heard.clear();
  radarOn = false; run(4 * kMin);
  CHECK(!watch.silent());
  run(70);
  CHECK(watch.silent() && heard.back().fault == 1 && heard.back().inBed == -1 && heard.back().breathing == -1);
  radarOn = true; run(10);
  CHECK(heard.back().fault == 0 && heard.back().inBed == 0);
  run(3 * kMin);
  CHECK(heard.back().inBed == 1);

  // Power cut: a blink is no news, a real one is
  heard.clear();
  fakePower.USBREGSTATUS = 0; run(2); fakePower.USBREGSTATUS = 1; run(5);
  CHECK(heard.empty());
  fakePower.USBREGSTATUS = 0; run(12);
  CHECK(heard.size() == 1 && heard[0].mains == 0 && heard[0].inBed == 1);
  fakePower.USBREGSTATUS = 1; run(12);
  CHECK(heard.back().mains == 1);

  // Nobody listens: told as soon as somebody does
  listening = false; heard.clear();
  someone = false; run(12 * kMin);
  CHECK(heard.empty());
  listening = true; run(10);
  CHECK(!heard.empty() && heard[0].inBed == 0);

  // A nonsense setting falls back to 10 minutes
  fakeHold = 0; someone = true; run(5 * kMin);
  CHECK(watch.inBed());
  someone = false; run(8 * kMin);
  CHECK(watch.inBed());
  run(3 * kMin);
  CHECK(!watch.inBed());

  // The chip's clock starts again at 0 after 49.7 days
  fakeHold = 10; someone = true; run(5 * kMin);
  run(300 - (millis() - roundAt) / 1000 + 1);
  const uint32_t jump = 0xFFFFFFFFu - 200000 - fakeMs;
  fakeMs += jump; roundAt += jump;
  run(10 * kMin);
  CHECK(watch.inBed() && !watch.silent() && heard.back().breathing == 120);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
