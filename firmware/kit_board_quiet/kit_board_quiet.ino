// For the small XIAO ESP32-C6 board inside the radar kit. Load it once, over the kit's own USB socket.
//
// It takes the place of the program that the kit is sold with, and keeps that board's Wi-Fi and
// Bluetooth off. The radar works by itself, and our own board listens to it.
void setup() {
  setCpuFrequencyMhz(80);
  // The line to the radar has to rest at HIGH. Nothing is ever sent.
  pinMode(D6, OUTPUT);
  digitalWrite(D6, HIGH);
  pinMode(D7, INPUT);  // our own board listens to the radar on this one
}

void loop() { delay(1000); }
