"""Sleep monitor board, in the monitor's own case. x and y are the case's own (as in case.part.txt)."""
import boardkit
from boardkit import Board, run

# KiCad wants a "power source" on the step-up chip's input. Here it comes through a diode and a fuse, which
# KiCad does not count as one, so the pin is described as an ordinary one.
_symbol = boardkit.symbol
def symbol(lib_id):
    s = _symbol(lib_id)
    if lib_id.endswith(":MT3608"):
        for unit in boardkit.kids(s, "symbol"):
            for p in boardkit.kids(unit, "pin"):
                if p[1] == "power_in" and boardkit.bare(boardkit.kids(p, "name")[0][1]) == "IN": p[1] = "passive"
    return s
boardkit.symbol = symbol

b = Board("sleep_monitor", "Sleep monitor board",
          outline=[(-32.4, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 48.0, .3), (38.4, 48.0),
                   (38.4, 69.7), (18.8, 69.7), (18.8, 68.4, .3), (1.2, 68.4, .3), (1.2, 70.7), (-19.2, 70.7), (-19.2, 68.4, .3), (-37.2, 68.4), (-37.2, 48.3), (-32.4, 48.3, .3)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-21.5, 55.5, 2.2), (11.5, 65.9, 2.2)],
          texts=[("5V", -28.5, 59.0, {"size": 0.8}), ("G", -28.8, 61.5, {"size": 0.8}), ("D7", -28.5, 64.0, {"size": 0.8})],
          notes=["Pins as in the program: D7 listens to the radar. D0 and D6 are free.",
                 "Whichever is higher, USB or the battery, feeds the step-up converter through D1 or D2. It gives 5.0 V: 0.6 V x (1 + 110k / 15k)."])
# The USB socket points at the charger's cable
b.core(xiao=(28.4, 58.8), wio=(-9.0, 59.7), rot=0, d0=None, d6=None, d7="RADAR_RX")
b.battery(plug=(-29.2, 48.4), fet=(-14.6, 44.6), res=(-10.6, 44.6), res_rot=90)
b.radio_caps(c10u=(-9.0, 65.8), c100n=(-9.0, 63.4))

B = "Mains charger or battery, whichever is higher"
b.add("D1", "Diode:1N5819", "Diode_SMD:D_SMA", "SS14", {1: "SYS_PWR", 2: "+5V"}, (9.6, 44.6), 0, "SS14", "Schottky diode 40 V 1 A, SMA", B)
b.add("D2", "Diode:1N5819", "Diode_SMD:D_SMA", "SS14", {1: "SYS_PWR", 2: "BAT+"}, (-4.6, 44.6), 180, "SS14", "Schottky diode 40 V 1 A, SMA", B)
b.add("F1", "Device:Polyfuse", "Fuse:Fuse_1812_4532Metric", "750mA hold", {1: "SYS_PWR", 2: "BOOST_PWR"}, (-9.0, 50.6), 0, "Resettable fuse, 750 mA hold, 6 V or more, 1812", "Resettable fuse, 1812", B)
b.res("R2", "1k", {1: "+5V", 2: "GND"}, (18.0, 44.6), 0, block=B)      # drains an idle charger, so that a power cut is noticed

B = "Step-up converter, 5.0 V for the radar kit"
b.cap("C4", "22uF", {1: "BOOST_PWR", 2: "GND"}, (16.4, 55.6), 90, "1206", "X5R 10 V", B)
b.add("U3", "Regulator_Switching:MT3608", "Package_TO_SOT_SMD:SOT-23-6", "MT3608", {1: "SW_PWR", 2: "GND", 3: "FB", 4: "BOOST_PWR", 5: "BOOST_PWR", 6: None}, (11.4, 54.6), 0, "MT3608", "Step-up converter chip, SOT-23-6", B)
b.add("L1", "Device:L", "Inductor_SMD:L_Changjiang_FNR6045S", "4.7uH", {1: "SW_PWR", 2: "BOOST_PWR"}, (9.6, 60.2), 0, "4.7 uH, 6 x 6 mm, saturates above 2 A", "Shielded power inductor 4.7 uH, 6 x 6 mm", B)
b.add("D3", "Diode:1N5819", "Diode_SMD:D_SMA", "SS14", {1: "RADAR_PWR", 2: "SW_PWR"}, (5.6, 53.2), 90, "SS14", "Schottky diode 40 V 1 A, SMA", B)
b.cap("C5", "22uF", {1: "RADAR_PWR", 2: "GND"}, (5.4, 48.2), 0, "1206", "X5R 10 V", B)
b.res("R3", "110k", {1: "RADAR_PWR", 2: "FB"}, (11.4, 48.6), 0, block=B)
b.res("R4", "15k", {1: "FB", 2: "GND"}, (11.4, 51.0), 0, block=B)
b.add("C3", "Device:C_Polarized", "Capacitor_THT:CP_Radial_D8.0mm_P3.50mm", "470uF 10V", {1: "RADAR_PWR", 2: "GND"}, (-24.9, 63.6), 0, "470 uF 10 V, 8 mm wide, at most 12 mm high", "Electrolytic capacitor 470 uF 10 V, 8 mm", B)

B = "Radar kit (MR60BHA2)"
b.jst("J2", "XH", 3, "RADAR", {1: "RADAR_PWR", 2: "GND", 3: "RADAR_TX"}, (-33.2, 59.0), 90, None, B)
b.res("R5", "1k", {1: "RADAR_TX", 2: "RADAR_RX"}, (-30.4, 54.2), 0, block=B)
run(b)
