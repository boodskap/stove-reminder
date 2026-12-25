"""Stove reminder board for the shared indoor case with a 36 mm bay. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
# The notch at x 4.9 to 17.1 goes round the post of the bar that holds the battery pack. The corner left of
# x = -22.6 stays free, because the push button reaches down there.
b = Board("stove_reminder", "Stove reminder board",
          outline=[(-32.4, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (4.9, 41.7), (4.9, 51.0), (17.1, 51.0), (17.1, 41.7), (32.4, 41.7),
                   (32.4, 76.7), (-22.6, 76.7), (-22.6, 60.2), (-34.2, 60.2), (-34.2, 48.2), (-32.4, 48.2)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in stove_reminder.ino: D0 buzzer (LOW = on) and push button, D6 SCL and D7 SDA of the heat sensor.",
                 "D0 is never driven HIGH. R5 keeps the buzzer off, also while the XIAO starts."])
b.core(xiao=(4.5, 63.0), wio=(23.1, 63.0), rot=0, d0="BUZZER_BUTTON", d6="SCL", d7="SDA")
b.battery(plug=(-14.8, 45.6), fet=(19.6, 70.2), res=(24.4, 70.2))
b.radio_caps(c10u=(19.6, 66.4), c100n=(24.4, 66.4))
b.jst("J2", "XH", 4, "HEAT SENSOR", {1: "+3V3", 2: "GND", 3: "SCL", 4: "SDA"}, (-6.4, 45.6), 0, {1: "3V", 2: "G", 3: "CL", 4: "DA"}, "Heat sensor (AMG8833 board)")
B = "Buzzer and push button, both on D0"
b.jst("J3", "XH", 2, "BUTTON", {1: "BUZZER_BUTTON", 2: "GND"}, (20.4, 46.0), 0, None, B)
b.pnp_switch(2, "BUZZER_BUTTON", "BUZZ+", q=(-12.0, 55.0), rb=(-12.0, 59.0), rp=(-12.0, 62.0), block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (-23.4, 51.6), 180, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B, {1: "+"})
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-17.0, 52.6), 90, "1N4148W", "Diode, SOD-123, takes the buzzer coil's kick", B)
run(b)
