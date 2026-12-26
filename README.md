# Sleep Monitor

A small radar box for the wall above an adult's bed. It reports whether somebody is in bed, and a rough breathing rate and pulse, without a camera, a microphone or anything to wear. You can print and build it yourself, to learn from or to develop further.

> [!CAUTION]
> **This is an uncertified proof of concept and not a medical device.**
>
> - **Never use it to watch over a baby, or anybody who is ill, frail or at risk.** It does not warn when breathing slows or stops, and it can't find sleep apnoea or any other illness.
> - **Don't draw conclusions about your health from it.** Nobody has compared its numbers with a medical instrument. If your sleep, breathing or heartbeat worries you, see a doctor, whatever it shows.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!WARNING]
> **Print files from before 25 December 2026, 23:15 India time, must not be printed or used.** All six parts have changed. In computer tests the first mount, case, lid and bar were too weak to hang over somebody's head, and the first pack had no holes for its cover's screws and a catch that may not have let go. Don't mix old parts with new ones.

| Closed, with its wall mount | Battery pack tipped out |
|---|---|
| ![The closed unit: the radar's window at the top, the battery pack below it with a bar across](docs/images/closed.png) | ![The bar turned aside and the battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 84 × 113 × 33 mm with its bar. The mount behind it turns it 45° downward. It covers 80 × 116 mm of the wall, and the whole unit stands out about 11 cm. The charger's cable, which leaves the upper end, is not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## What it does

- **Reports three things:** `in_bed`, and while somebody lies still in the beam, the usual `breathing` rate and `pulse` of the last five minutes.
- **Sends them by radio** to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass them on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway instead.
- **Tells when its radar has gone silent,** as `sensor_fault`.
- **Goes on in a power cut,** for about five hours by calculation. It runs from a USB phone charger.
- **Stays dark and quiet.** It has no lamp and no beeper.

## What it can't do

- **Notice trouble.** There is no alarm for breathing or pulse, on purpose. A missing rate says nothing about the person: the radar also loses people who turn over, move, or lie out of its beam.
- **Tell people apart.** With two people or a pet in the bed, the numbers can belong to either, or to neither.
- **Follow you around.** The radar's maker recommends the rates only for sleep, not at a desk or during exercise.
- **Measure sleep.** It doesn't know whether you are asleep, or in which stage of sleep.

## Where to put it

![The unit on the wall, 1 m above the mattress at the head of the bed, pointing 45 degrees down toward the chest](docs/images/where_it_goes.png)

This is how [Seeed describes it](https://wiki.seeedstudio.com/getting_started_with_mr60bha2_mmwave_kit/) for its radar: 1 m above the head of the bed, tilted 45° down toward the middle of the bed, with no more than 1.5 m to the chest. The least distance in its [data sheet](https://files.seeedstudio.com/wiki/mmwave-for-xiao/mr60/datasheet/MR60BHA2_Breathing_and_Heartbeat_Module.pdf) is 0.4 m. It claims 90 % accuracy for both rates, which we have not tested.

- **Use all four wall screws, with plugs that suit your wall, and never tape.** It hangs over somebody's head. Don't screw it to crumbling plaster.
- Turn the bar over the battery pack every time. If the pack's latch lets go, the bar should still catch it.
- Tie the cable to the slots at the top of the mount, and lead it along the wall from there, away from the pillow. If somebody catches it, the mount then takes the pull and not the case.
- Keep moving things out of the beam, such as a fan or a curtain in the wind. Seeed also warns of large metal parts, mirrors, a second radar nearby, and walls that shake.

## How it fits together

![Cutaway of the sleep monitor on its tilted wall mount, with the radar kit behind the open window of the lid and the battery pack below it](docs/images/cutaway.png)

![Exploded view of the sleep monitor with its main parts named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. The antenna, wires, contacts and screws are left out.

## Parts and cost

About **₹6,900** before delivery, if you have a spare phone charger and cable. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed MR60BHA2 radar kit, 60 GHz ([Robu](https://robu.in/product/seeedstudio-60ghz-mmwave-human-breathing-and-heartbeat-sensor-mr60bha2/)) | 4,309 |
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MT3608 step-up board, adjustable ([Robocraze](https://robocraze.com/products/mt3608-dc-dc-boost-module-2v-24v)) | 35 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| 2 Schottky diodes 1N5819 ([Robocraze](https://robocraze.com/products/1n5819-diode-pack-of-5), pack of 5) | 9 |
| Resettable fuse, 750 mA hold current | 10 (est.) |
| 2 resistors 1 kΩ, and a 470 µF 10 V capacitor | 20 (est.) |
| Screws, listed below | 70 (est.) |
| About 260 g of PETG filament | 310 (est.) |
| Wire, heat-shrink tube, foam, mounting tape, 2 small cable ties, epoxy | 100 (est.) |
| USB phone charger with a BIS mark, 5 V and 2 A, and a USB-C cable with a straight plug | have one, or 250 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

| Screws | For |
|---|---|
| 3 × M2.5 × 8 mm, pan head | Pack cover |
| 4 × M2.5 × 8 mm, countersunk | Lid |
| 1 × M2.5 × 12 mm, pan head | Turn bar |
| 3 × self-tapping 4 × 16 mm, head under 3.5 mm high | Case to mount: two behind the pack, one under the cable slot |
| 1 × self-tapping 3 × 20 mm, head at most 6 mm wide | Case to mount, beside the radar kit |
| 4 × M2 × 5 mm, pan head. A longer one can come through the floor | Only with the circuit board: board to case |
| 4 × wall screw, 4 mm thick, with plugs for your wall | Mount to the wall |

The radar kit is more than half of the cost, and shops differ a lot. [Probots](https://probots.co.in/seeed-studio-mr60bha2-60ghz-mmwave-breathing-heartbeat-sensor-kit-with-xiao-esp32c6.html) listed a kit under the same name for ₹1,299. Ask them what is in the box: at that price the whole monitor would cost about ₹3,900.

Buy the **MR60BHA2**. The MR60FDA2 looks alike, but it looks for falls and does not give these rates.

## Printing

> [!TIP]
> **Measure the radar kit before you print.** Seeed's data sheet gives only the bare radar inside (25 × 31.5 mm), not the kit. We took 54 × 35 × 22 mm from a review, with the radar behind the large front face. If yours differs, change `kit_l`, `kit_w` and `kit_h` in [`case.part.txt`](hardware/source/case.part.txt). It holds kits up to that size. For the contacts and the charger board, change `contact_l` and `contact_w` there and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one.

Use PETG with 0.2 mm layers. Nothing needs supports, and the files already lie the right way up, which matters for their strength. Do not use PLA: the electronics are always warm.

| One each, from [`hardware/stl`](hardware/stl) | Walls | Infill |
|---|---|---|
| `case.stl` | 6 | 60 % |
| `tilted_mount.stl` | 6 | 20 % |
| `lid.stl`, `pack_shell.stl` | 4 | 30 % |
| `pack_lock.stl` (the turn bar), `pack_cover.stl` | 4 | 60 % |

[`sleep_monitor_plate.3mf`](hardware/sleep_monitor_plate.3mf) holds them all together with these settings. Check that your slicer took them over. The STL files carry no settings, so enter them yourself: with fewer walls the parts are weaker. The mount alone takes about 160 g.

[`sleep_monitor.step`](hardware/sleep_monitor.step) is for changing the parts in a CAD program. `tilt` in [`tilt.part.txt`](hardware/source/tilt.part.txt) changes the angle of the mount. The strength below was worked out for 45° only.

The lid has an open window over the radar kit, so that no plastic of ours is in the beam.

### How strong it should be

These are **computer estimates, not tests of a real print**. They are for PETG at 60 °C and a short pull. A factor of 2 means that the part should break at twice the load, and we aimed for at least that.

| Load | Factor |
|---|---|
| 20 N (about 2 kg) from the battery pack on the turn bar | 2.6 |
| 20 N on the lid, where the bar is screwed on | 2.3 |
| 20 N on the case, at the pack's latch | 2.2 |
| 50 N (about 5 kg) on the upper end of the case: outward, downward | 3.2, 2.5 |
| 50 N on the mount: downward, away from the wall, sideways | 3.8, 5.1, 2.9 |
| 50 N on the charger's cable, tied to the mount | 4.8 |
| 5 N, more than the unit weighs, on the mount for ten years at 40 °C | 12.5 |

A poor print, whose layers hold badly together, could break at **less than half of these loads**. The screws, the plugs, your wall and a drop were not simulated. The pack's own catch and tabs came out at 2.3 and 2.4 with 20 N, but for 40 °C. Throw away a part with gaps or cracks, and do the pull test in step 13 below.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO nRF52840 BAT+, BAT− pads |
| Phone charger's cable | XIAO nRF52840's own USB-C socket |
| 1 kΩ resistor | Between its 5V and GND |
| Its 5V, and battery pack + | Each through its own 1N5819, stripe away from it, to the 750 mA fuse |
| Fuse, GND | Step-up board VIN+, VIN− |
| Step-up board VOUT+, VOUT− (5.0 V) | 5V and GND of the radar kit |
| 470 µF capacitor | Between VOUT+ and VOUT−, stripe to VOUT− |
| D7 of the radar kit, through a 1 kΩ resistor | XIAO nRF52840 D7 |

The radar kit has a small board of its own inside, a XIAO **ESP32-C6**. The three wires go to that board's pads 5V, GND and D7. D7 is where the radar speaks, and our board only listens in, so the small board stays where it is. Seeed's [circuit drawing](https://files.seeedstudio.com/wiki/mmwave-for-xiao/mr60/sch/mmWave_Sensor_SCH_V1.0.pdf) shows these connections.

The two diodes pass on whichever voltage is higher, so the battery takes over at once in a power cut. The other 1 kΩ resistor drains an idle charger, so that a power cut is noticed quickly. Leave D1 to D6 and D8 to D10 of the nRF52840 board free of wires. Its BAT pads are underneath: solder that lead before the radio board covers them.

> [!WARNING]
> Once the 5 V wire is on the radar kit, leave the kit's own USB sockets empty. Two supplies would push against each other.

## Circuit board

The pictures of the board are [at the top of this page](#sleep-monitor).

The board replaces the wiring above, the step-up board and the loose parts. The two radio boards and the radar kit are the same bought ones, and the program does not change. You can still build the monitor with wires instead.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/sleep_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the wiring:** the step-up converter is on the board and set to 5.0 V by two resistors, so there is no screw to turn. A transistor protects the XIAO and the converter from a battery that is connected the wrong way round. Check the polarity with a meter all the same.

| File in [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| [`fabrication/sleep_monitor_gerbers.zip`](hardware/pcb/fabrication/sleep_monitor_gerbers.zip) | The board maker. Order 2 layers, 1.6 mm, lead-free finish |
| [`sleep_monitor_parts_list.csv`](hardware/pcb/fabrication/sleep_monitor_parts_list.csv), [`sleep_monitor_placement.csv`](hardware/pcb/fabrication/sleep_monitor_placement.csv) | Having the small parts fitted. Fill in the shop's part numbers, and check the direction of each part in the maker's preview |
| [`sleep_monitor_schematic.pdf`](hardware/pcb/fabrication/sleep_monitor_schematic.pdf), [`sleep_monitor_assembly_drawing.pdf`](hardware/pcb/fabrication/sleep_monitor_assembly_drawing.pdf) | Building and reviewing |
| `sleep_monitor.kicad_pro` | Changing it in KiCad 9 |

| Plug | Goes to |
|---|---|
| `BATTERY`, JST PH with 2 pins: +, − | The contacts in the case's tower |
| `RADAR`, JST XH with 3 pins: 5V, G, D7 | 5V, GND and D7 of the board inside the radar kit |

To put it together:

1. Solder the small parts, or have the board maker do it. F1, the fuse, is missing in the pictures. Then solder the two sockets and the 470 µF capacitor, with its stripe away from the + mark.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on, with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and the two wires, and cut everything under the board to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The other way round, the supply is on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. With the battery and the radar unplugged, power it from USB. Measure 5.0 V between 5V and G at the `RADAR` plug's socket, and load the program. Only then plug in the radar.
6. Check the battery's polarity with a meter, and plug it in without USB. Whenever you connect both, connect the battery first.
7. Fasten the board to the four posts in the case with M2 × 5 mm screws. Do all soldering before the battery goes into the case.

Measure your radio boards before you order. We assumed 8.5 mm for the LoRa board's sockets and 1.2 mm for the thickness of both boards. With those, the LoRa board ends 3 mm below the lid.

## Loading the programs

### 1. The radar kit's own board, before you wire it

As sold, it runs a home automation program with Wi-Fi. This step replaces that with one that does nothing. **The original is gone after that**; Seeed's wiki tells how to put it back.

1. In the Arduino IDE's Boards Manager, install **esp32 by Espressif Systems**.
2. Connect the kit by the USB socket of its small XIAO board. Open [`firmware/kit_board_quiet`](firmware/kit_board_quiet), choose **XIAO_ESP32C6**, and upload.

### 2. The XIAO nRF52840

**Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open [`firmware/sleep_monitor`](firmware/sleep_monitor), choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A safety timer starts the chip again if the program stops for 15 minutes. It watches two things: the part that listens to the radar and the part that sends the reports. So neither can stop without being noticed.

## Putting it together

![Inside of the case: the radar kit at the top, the step-up board and the radio below it, the battery cell and its charger at the bottom](docs/images/inside.png)

1. **Set the step-up board first**, if you build with wires. Power it, and turn its small screw until a meter shows 5.0 V between VOUT+ and VOUT−. It can take many turns. Only then connect the radar.
2. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
3. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
4. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover, and charge the pack through its own USB-C socket until its light shows that it is full.
5. Open the radar kit and solder its three wires. Close it again, with the wires led out at a side that is free. You may have to file a small notch.
6. Lay the kit between the low fences on a little thin foam, front up. Which way round does not matter for the fit.
7. With the circuit board, screw it to its four posts, as described above. Without it, put about 3 mm of foam that doesn't conduct beside the posts, tape the step-up board on top, and tape the radio to the floor. Either way, the USB socket points toward the cable slot. Lay the LoRa antenna flat along the wall beside the radio, away from the battery and not in front of the radar.
8. **Screw the empty mount to the wall** with four screws, two above and two below, with its deep end up. The case covers the lower two later.
9. Fasten the case to the mount while the lid is still off: two 4 × 16 mm screws through the floor where the pack goes, one under the cable slot, and the 3 × 20 mm screw beside the radar kit. Take the kit out for a moment if it is in the way. Tighten them by hand only, because they cut their own thread.
10. Plug the cable into the XIAO nRF52840, lay it into the slot, and put a cable tie round it just inside the wall, so that it cannot be pulled out.
11. Tie the cable to the two slots at the top of the mount as well, and leave a little slack between there and the case.
12. Screw the lid on, and then the bar with the 12 mm screw, just tight enough to turn it by hand. Put the pack's two tabs into the slots, press the other end down until it clicks, and turn the bar over it.
13. **Before anybody sleeps under it, pull.** With nobody below, pull the case downward and outward, and then the pack and the cable, each about as hard as you would lift a 1-litre bottle of water. Nothing may crack, bend or come loose. Look at it again after a week, and then every few months.

## Check it

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there, with `in_bed` at no.
2. Lie down on your back, breathe calmly, and stay for ten minutes. After two minutes `in_bed` turns to yes. The next report or the one after it brings a breathing rate and a pulse.
3. Count your own breaths and pulse for a minute and compare. That tells you whether it is aimed well, not whether it is accurate.
4. No rates? Aim it better: change its height, or `tilt`. If `in_bed` stays at no, the radar may be more than 1.6 m from you.
5. Get up. `in_bed` turns to no after ten minutes.
6. Pull out the charger with the battery in place. Within some seconds `mains_on` turns to no.

If `sensor_fault` appears after five minutes, no messages come from the radar. Check the D7 wire and the 5.0 V.

## What it reports

It reports every five minutes, and at once when somebody goes to bed or leaves it:

| Name | Meaning |
|---|---|
| `in_bed` | somebody has been within 1.6 m for two minutes. Left out while the radar is silent |
| `breathing_per_min` | the middle value of the breathing rates since the last report, in steps of 0.5 |
| `pulse_bpm` | the same for the pulse |
| `sensor_fault` | the radar has sent nothing for five minutes |
| `mains_on` | whether the charger gives power |
| `battery_mv`, `battery_low`, `charging` | its battery |

A rate is **left out** when there were fewer than 30 seconds of it, and it is never reported as 0. The radar works the rates out itself. The program takes their middle value, so that a few wild ones do no harm. It skips the first minute after somebody comes into view, and leaves out rates that are hardly possible: breathing outside 4 to 40, and a pulse outside 30 to 200.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 300 | Time between reports |
| `hold_min` | 10 | `in_bed` turns to no when nobody was seen for this many minutes |

Change these on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO nRF52840 to a computer, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"period_s": 900}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

The radar kit takes about 0.8 W all the time, so this is not a product for battery alone. In a power cut the pack should last **about five hours** by calculation: about 290 mA from about 1500 usable mAh, less for an ageing cell. This is not measured. The receiver and your router need power of their own to pass anything on during that time.

The XIAO nRF52840 recharges the pack with about 100 mA and gives up after 10 hours, which may not fill an empty one. After a long power cut, charge the pack through its own USB-C socket, in the case or out of it. To take it out, turn the bar aside, press the button at the pack's end toward the pack, and lift that end. Hold the pack while you do it, because the unit faces down. The monitor runs on without it, but not in a power cut.

> [!WARNING]
> - Charge the pack where you can see it, on a hard surface and at room temperature, not on the bed. Its charger board gets warm, so keep the slots open.
> - The pack stays on a charger all the time. Look at it every few months. If it bulges or its cover no longer sits flat, stop using it.
> - Do not use a swollen, dented or unprotected cell.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Privacy

It takes no pictures and records no sound, but when somebody sleeps, and how, is personal. Ask everybody who uses the bed before you hang it up, and guests too. Never use it on somebody in secret.

Readings to the home receiver are signed, so they cannot be forged without your key, but they are **not encrypted**. Somebody nearby with a LoRa radio could read them. LoRaWAN encrypts them. Decide who may see the readings on the platform that you send them to.

## Radio rules

The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. The radar sends with low power around 60 GHz. We could not confirm from an official source that this band is free to use in India, so ask before you go beyond an experiment. Other countries have other rules.

## Packaging

![The open box from above, with the sleep monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 240 x 225 x 135 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** breathing and pulse against a reference instrument, with many adults of different build, in different positions, with blankets, a ceiling fan and a second person in the bed. Then how often `in_bed` is wrong, the backup time, the warmth inside the case, the radio's range, and how much the printed parts, the screws and the wall really hold.
- **Decide what it is.** Sold to give health information, it is likely to count as a medical device. In India, ask CDSCO how the Medical Devices Rules, 2017 class it, before you design further. That brings a quality system (ISO 13485), risk management (ISO 14971), electrical safety (IEC 60601-1) and software rules (IEC 62304), and tests with people need ethics approval. Even as a wellness product, its claims must stay within what was measured.
- **Change the hardware:** as the next step for the circuit board, one board with its own certified radio module in place of the two radio boards. Then the bare radar module with its own clean 3.3 V supply on one circuit board, in place of a kit that contains a second computer. A charger made for standby use, a switch that turns the radar off, and a flame-retardant plastic such as UL 94 V-0.
- **Protect the data:** encryption on the home link, consent, and a way to delete readings. In India, look at the Digital Personal Data Protection Act, 2023.
- **Look into:** WPC equipment type approval for both radios, limits for exposure to radio waves, IEC 62368-1, BIS registration for the cell (IS 16046 Part 2) and the charger, UN 38.3 for shipping the cells, and the rules for battery and electronic waste. Rules change, so ask for the current list.

## What was checked

The main program compiles and links for the XIAO nRF52840. Its logic was tested on a computer against a pretend radar, with noise on the line, silence and power cuts. In the 3D model, no parts collide, closed or in the positions that we looked at while the pack tips out. The strength of the parts was simulated on a computer, not tested. The screw heads and wires are not in the model. The circuit board passes KiCad's electrical and design rule checks and fits into the model of the case, but nobody has reviewed, made or tested it. The small program for the kit's own board was not compiled. The radar's messages were taken from [Seeed's library](https://github.com/Love4yzp/Seeed-mmWave-library), not from a real kit.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/sleep_monitor`](firmware/sleep_monitor) | The program. `sleep_monitor.ino`, `sleep_watch.h` and `radar_reader.h` are about the radar. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`firmware/kit_board_quiet`](firmware/kit_board_quiet) | The small program for the board inside the radar kit |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source`, with its strength tests. The circuit board is in `pcb`: `board.py` describes it, and the tool that turns it into the KiCad files is not in this repository |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
