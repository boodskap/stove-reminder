# Stove Reminder

A small battery box that looks at your stove from a distance and beeps when the stove has been hot for a long time and nobody has pressed its button. You can print and build it yourself.

| Closed, on its tilted mount | Bar turned aside, battery pack tipped out to charge |
|---|---|
| ![The closed unit with its window, red button, beeper slots and the bar that holds the battery pack](docs/images/closed.png) | ![The bar turned aside and the battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 86 × 81 × 24 mm, and a turning bar on its front holds the battery pack in. The mount behind it is 82 × 81 mm and up to 38 mm deep.

![The circuit board from above and below](docs/images/pcb.png)

![The circuit board with the two radio boards on it](docs/images/pcb_assembled.png)

> [!WARNING]
> **It only reminds. It cannot turn the stove off.** This is an uncertified proof of concept, and it must not replace a smoke alarm, a gas alarm or somebody watching the stove.
> - **It cannot smell gas.** If the flame goes out while gas still flows, the stove looks cold to it, and it stays silent.
> - Don't rely on it for a person who may forget the stove because of illness. Ask about an approved device that shuts the gas or power off.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

## What it does

- **Beeps when the stove has been hot for 30 minutes.** It beeps again every 5 minutes for an hour, and then every half hour for as long as the stove stays hot. You can change the 30 minutes.
- **One button.** Hold it for a second to say "I am here", and the 30 minutes start again.
- **Stops by itself** some minutes after the stove is switched off, usually while the pot is still hot.
- **Tells you elsewhere too.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the news on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. The beeps work without either.
- **Takes no pictures.** The sensor sees 64 coarse spots of heat, and only the hottest one is reported.

```mermaid
flowchart LR
  A[Heat of the stove] --> B[Stove reminder]
  B --> C[Beeps]
  B -- LoRa --> R[Home receiver]
  B -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## How it fits together

![Cutaway of the stove reminder on a tiled kitchen wall, tilted down, with the right half of its front removed to show the heat sensor, radio, buzzer and battery](docs/images/cutaway.png)

![Exploded view of the stove reminder with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. Screws, wires, the antenna and the magnetic contacts are not shown.

## Where to put it

![The unit on a side wall, 1.2 to 2 m from the nearest flame, tilted down toward the stove](docs/images/where_to_put_it.png)

**1.2 to 2 m from the nearest flame, to its side, and never nearer than 1 m.**

- **Not nearer, because of the battery.** Lithium cells of this size are commonly rated for use up to 60 °C and for charging only up to 45 °C. The table below shows our estimate.
- **Not farther**, because each of the sensor's spots is about 13 cm wide at 1 m and 26 cm at 2 m. A pot that fills only part of a spot looks cooler than it is.
- **Never above the stove, or on or in the hood.** Hot air, steam and grease rise there, and it could fall into the flame.
- **Not on a gas pipe or beside a cylinder.** It is not explosion-proof.
- **Where the cook doesn't block the view for long,** and where the sun shines neither on the unit nor on the stove.

| Distance from the flames | Case warmer than the room by about | In a kitchen at 40 °C |
|---|---|---|
| 0.5 m | 48 °C | 88 °C, far too hot |
| 1 m | 12 °C | 52 °C, little to spare |
| 1.2 m | 8 °C | 48 °C |
| 2 m | 3 °C | 43 °C |

This is a sum and not a measurement. It takes two large burners of 3 kW each, assumes that a quarter of their heat is radiated evenly in all directions, and that the case loses 10 W per m² for each degree. Measure your own spot with a thermometer behind the unit while everything is on. If it passes 45 °C, move the unit away.

As a second check, the unit reports `sensor_fault` and beeps five times an hour when its own sensor reaches 50 °C. That is a warning and does not protect the battery.

## What it can't do

- **Shiny pots look cooler than they are.** Polished steel gives off little heat radiation. The burner and the pan supports help, but try it with your own pots.
- **Induction and electric plates** heat only the pot or the plate, so a shiny pot on induction may not be noticed.
- **It counts heat, not flame.** A heavy pot that cools very slowly can cause a needless reminder. A tray from the oven or a kettle in view counts too.
- **It sees one stove as a whole.** With two burners on, it can't tell which one was forgotten.
- **Something in front of it** for more than five minutes looks like a cold stove.
- **The beeper is small.** You may not hear it in another room, so set up a receiver if that matters.

## Parts and cost

About **₹4,800** before delivery. Half of it is the heat sensor. Prices were on Indian shops' pages or in search results in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| AMG8833 heat sensor board, 8 × 8 spots, at most 26 × 26 mm ([Zbotic](https://zbotic.in/?p=444188)) | 2,365 |
| Active buzzer board, 3.3 to 5 V, **that sounds while its signal is LOW** ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| Push button PBS-110, 7 mm, "press through" (normally open) ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 29 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Screws: see the list below | 70 (est.) |
| About 140 g of PETG or ASA filament | 155 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, epoxy | 130 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

**Screws**

| Screw | Number | For |
|---|---|---|
| M2.5 × 8 mm, pan head | 3 | The pack's cover |
| M2.5 × 8 mm, countersunk | 4 | The lid |
| M3 × 16 mm, pan head | 1 | The turning bar |
| 4 × 12 mm self-tapping, pan head at most 3 mm high | 2 | Case to mount, behind the pack |
| 3.5 × 12 mm self-tapping, countersunk | 2 | Case to mount, in the upper corners |
| 4 mm countersunk wall screws, with plugs that suit your wall | 4 | Mount to wall |
| M2 × 5 mm, no longer | 3 | Only for the [circuit board](#circuit-board) |

Adafruit's AMG8833 board also fits and costs about ₹4,200. Grove's board is too long for this case. Why not a cheap single-spot sensor such as the GY-906? It averages everything in a wide cone, and at a safe distance a pot nearly disappears in that.

## Printing

> [!TIP]
> Measure the parts before you print, because their sellers do not state every size. The sensor chip and the button's hole are `chip_l`, `chip_w` and `button_d` in [`lid.part.txt`](hardware/source/lid.part.txt). The button may reach at most 17 mm behind the lid's face. For the contacts and the charger board, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one.

Use ASA or PETG with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. **Do not use PLA**: it softens at a lower temperature.

| File in [`hardware/stl`](hardware/stl) | Copies | Infill |
|---|---|---|
| `case.stl` | 1 | 25 % |
| `lid.stl` | 1 | 30 % |
| `tilted_mount.stl`, **with 6 walls** | 1 | 50 % |
| `pack_lock.stl`, the turning bar | 1 | 60 % |
| `pack_shell.stl` | 1, or 2 with a spare pack | 30 % |
| `pack_cover.stl` | 1, or 2 with a spare pack | 60 % |

**Do not mix these with parts printed from files before 25 December 2026, 23:00 India time.** Those had a weaker catch, no bar and a narrower mount.

[`stove_reminder_plate.3mf`](hardware/stove_reminder_plate.3mf) holds them all together, and [`stove_reminder.step`](hardware/stove_reminder.step) is for changing them in a CAD program. The mount tilts by 20°. `tilt` in [`tilt.part.txt`](hardware/source/tilt.part.txt) changes that.

### Will it hold?

We simulated the printed parts in PETG. The last column says how many times the load they would carry. We aimed for at least 2.

| Load | Weakest part | Times |
|---|---|---|
| Pack pulled with 2 kg, bar closed | case at the bar | 3.3 |
| Pack pulled with 2 kg, bar open | pack's catch | 2.3 |
| Unit pulled away from the wall with 5 kg | case | 2.9 |
| Unit pulled down with 5 kg | case | 3.0 |
| Mount pulled sideways with 5 kg | mount | 4.7 |
| Its own weight, taken as 0.5 kg, for ten years | case | 6.7 |

The short pulls are at 50 °C and the ten years at 40 °C, except that the pack's own catch and tabs were done for the shared battery pack at 40 °C.

These are estimates and not a test. They leave out the wall, its plugs, the screws and a fall, and a poor print can be less than half as strong. Pull at it with about 2 kg on the table before you hang it up.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Heat sensor VIN (or VCC), GND | 3V3, GND |
| Heat sensor SCL, SDA | D6, D7 |
| Buzzer board VCC, GND | 3V3, GND |
| Buzzer board I/O | D0 |
| Push button | Between D0 and GND |

**Before you join the two boards, cut the XIAO's D0 pin.** By Seeed's drawings, the radio board has its own 10 kΩ resistor and a small button on D0. That button would act like yours.

1. Solder the battery lead to the BAT pads under the XIAO, because the radio board covers them later.
2. With the USB socket at the top, D0 is the first pin on the left. Cut it flush with its black strip, so that it can't enter the radio board. If the strip isn't soldered yet, pull that one pin out of it instead.
3. Join the boards, and solder a wire to D0 on the XIAO itself.
4. Check with a meter between D0 and 3V3, with no battery, no USB and nothing else on D0 yet. If it shows about 10 kΩ, the pin still touches the radio board.
5. Now connect the buzzer board and the button to that wire, and then the rest.

The button and the buzzer share D0, because the radio board leaves only three pins free. So the buzzer sounds for as long as you hold the button. **A buzzer board that sounds while its signal is HIGH does not work here.** The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [at the top of this page](#stove-reminder).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/stove_reminder_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Files**, in [`hardware/pcb`](hardware/pcb): the [schematic](hardware/pcb/fabrication/stove_reminder_schematic.pdf), the [assembly drawing](hardware/pcb/fabrication/stove_reminder_assembly_drawing.pdf), the [parts list](hardware/pcb/fabrication/stove_reminder_parts_list.csv), and the KiCad 9 project.

**To order it,** send [`stove_reminder_gerbers.zip`](hardware/pcb/fabrication/stove_reminder_gerbers.zip) to a board maker: 2 layers, 1.6 mm thick, lead-free finish. Measure these on your own parts first, because we could not confirm them: the socket height under the LoRa board (8.5 mm), the buzzer's pin spacing (7.6 mm), and the pin order of the SS8550 transistor.

**What it adds:** its own buzzer, so you need no buzzer board, and protection against a battery connected the wrong way round. D0 is not joined to the LoRa board here, so **no pin has to be cut**.

| Plug | Type | For |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins | The pack's contacts in the case. + and − are printed beside it |
| J2 HEAT SENSOR | JST XH, 4 pins | 3V, G (GND), CL (SCL), DA (SDA) |
| J3 BUTTON | JST XH, 2 pins | The push button, either way round |

Ready-made battery leads often have + and − swapped. Compare the colours with the print and check with a meter.

1. Solder the small parts, then the plugs and the buzzer, with its + where the board says so.
2. Solder short wires from the XIAO's BAT pads to the + and − holes under it, and then the XIAO.
3. Solder the LoRa board's two pin headers and put it on **face down**, with its button at the end marked BUTTON. Fit the antenna.
4. Cut all pins under the board to 2 mm. The case leaves 2.5 mm there.
5. With nothing connected, check with a meter that these are not joined: BAT+ and GND, 3V3 and GND, 5V and GND.
6. **Load the program now, over USB and without the battery.** The USB socket can't be reached in the case.
7. Unplug USB, check the battery plug's + and −, and only then connect the battery.
8. After the case is on its mount, fasten the board to the three posts with M2 × 5 mm screws. Longer ones would go through the floor.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**. The heat sensor needs no library.
3. Open `firmware/stove_reminder`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It beeps once when it starts. If it sounds without stopping, the buzzer board is the wrong kind, or the button is wired across the wrong pins.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case: button, heat sensor and radio side by side, with the buzzer below](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Solder wires straight to the heat sensor's board, without its header pins. Press the chip into the frame inside the lid, so that its lens looks out of the window. Hold the board with two small dots of glue at its corners. **Don't touch the lens, and keep glue off it.**
3. Fix the button in its hole, with its nut inside.
4. Lay out the buzzer board and the radio on the floor of the case, with the antenna flat along the outer wall. Insulate every joint. Don't stick them down yet: the screws of step 8 come first. The buzzer board then goes on foam tape about 2.5 mm thick, level with the posts. If you use the [circuit board](#circuit-board), it takes the place of both.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself. No screw or wire end may touch the cell.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. Screw the mount to the wall through **all four** holes. The thick end goes up to look down, or to one side to look sideways. Tape alone can let go in a warm kitchen.
8. Put the case on the mount and fasten it with four screws: the two 4 × 12 mm ones through the floor behind the pack, and the two countersunk ones in the upper corners. Drive them in fully, so that the pack and the electronics don't touch their heads. Then fix the electronics in place.
9. Screw on the lid. Then screw the bar onto it with the M3 × 16 mm screw, just tight enough that it turns by hand but not by itself.
10. Turn the bar toward the flame sign. Put the pack's two tabs into the slots, and press the other end down until it clicks. **Turn the bar back over the pack.**

## Check it

1. Boil water in your shiniest pot, on the burner that is farthest from the unit.
2. After five minutes, hold the button for a second. The unit looks at the stove for about three seconds and answers:

   | Beeps after you let go | Meaning |
   |---|---|
   | 2 | It sees heat. The time starts again |
   | 1 | It sees no heat |
   | 5 | The sensor doesn't answer, or the unit is too hot. Check its wires and its place |

3. One beep? Turn the mount, go a little nearer but not under 1 m, or lower `threshold`. Below about 40 °C it may take people for a stove.
4. Try each burner. Then set `alarm_delay_min` to 5, stay in the kitchen, and wait for the reminder. Put it back to 30 afterwards.
5. When the stove and the pot have cooled down, hold the button again. It should give one beep.

Never leave a stove alone to test this.

## How it decides

It looks every two minutes while the stove is cold, and every minute while it is hot. The stove is "hot" when the hottest of the 64 spots is at least 42 °C, which is above skin temperature with the sensor's typical error of 2.5 °C.

A hot pot stays hot long after the flame is out. So the unit compares the heat with that of ten minutes before:

- If it fell by 1.5 °C or more, that minute is not counted.
- If it fell by 5 °C or more, the stove was switched off or turned down, and the time starts again.
- If there was no heat for five minutes, the stove is off. Walking past it doesn't matter.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The stove reminder has its own card there.
2. Open the card's settings to give it a name and to change how it works.

| Name | Meaning |
|---|---|
| `left_on` | hot for longer than the set time. The receiver warns by itself |
| `temperature_c` | the hottest spot. The sensor can't tell more than about 80 °C |
| `running` | the stove is hot |
| `run_time_min` | how long it has been hot since the button was last pressed |
| `sensor_fault` | the heat sensor did not answer three times, or the unit is hotter than 50 °C |
| `battery_mv`, `battery_low` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `alarm_delay_min` | 30 | Remind after this many minutes |
| `threshold` | 42 | The stove is hot from this many °C |
| `buzzer` | 1 | 0 makes it silent. It then only reports |
| `period_s` | 1800 | Time between reports. A reminder is told at once |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the program again.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"alarm_delay_min": 45}`. `{"link": "receiver"}` goes back to the home receiver.

A gateway does not say whether it heard a report, so a single `left_on` can get lost on the way.

## Battery

**Expected life: about 5 months on one charge.** This is a calculation and not a measurement, from about 1500 usable mAh:

| Use | mAh a day |
|---|---|
| The heat sensor, asleep (0.2 mA) | 4.8 |
| Looking at the stove, with three hours of cooking | 2.5 |
| The cell's own loss | 1.5 |
| Sleeping, and looking at the button twice a second | 0.7 |
| 48 reports | 0.5 |
| **Together** | **about 10** |

Sums like these tend to be hopeful, and a light or a voltage regulator on the sensor board takes more, so expect less until you have measured it. When the battery is low, the receiver says so, and the unit gives one long beep each time the stove is lit.

To charge:

1. Turn the bar toward the flame sign. Press the button at the pack's end toward the pack, and lift that end out. The unit stays on the wall, **and does not remind you meanwhile**. A second pack makes this short.
2. Plug a standard USB cable and charger into the pack, **away from the stove**. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks. **Turn the bar back over the pack.**

> [!WARNING]
> - Do not charge the pack while it is in the unit by the stove: 45 °C is the usual limit for charging. Charge it where you can see it, on a hard surface, at room temperature, and never beside a gas cylinder.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented or unprotected cell. If the pack bulges or its cover no longer sits flat, stop using it.

## Care

Grease on the lens makes the stove look cooler. Once a month, wipe the lens gently with a cotton bud and a little isopropyl alcohol, with the stove off, and then check with the button that it sees heat the next time you cook.

## Privacy and radio

- Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. Somebody nearby could learn when you cook. LoRaWAN encrypts them.
- The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the stove reminder and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 235 x 170 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** how well it sees different stoves, pots and burners from 1 to 2 m, also on induction; missed and needless reminders over weeks in real kitchens; the unit's own temperature on a hot day; whether two seconds of warm-up are enough, since the sensor's maker gives 15 seconds for a steady output; the effect of grease; the beeper's loudness; the real current.
- **Improve:** a single circuit board with its own certified radio module in place of the two bought boards, and with a switch for the sensor's power, which could nearly double the battery's life. A cell or a chemistry that stands more heat, and a cut-off that disconnects it. A window that lets heat radiation through and can be wiped. A louder beeper. Finding each burner by itself. A presence sensor, so that it need not beep while somebody cooks.
- **Case:** an injection-moulded, flame-retardant plastic such as UL 94 V-0.
- **Look into, for India:** WPC equipment type approval for the radio, BIS registration for the cell (IS 16046 Part 2), and the rules for battery and electronic waste. Elsewhere, for example CE with the Radio Equipment Directive, or FCC. For devices that prevent fires on electric hobs, Europe has EN 50615, which shows what is expected of a real safety product. Rules change, so ask a test laboratory for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/stove_reminder`](firmware/stove_reminder) | The program. `stove_reminder.ino`, `stove_watch.h` and `heat_sensor.h` are about the stove. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model and its load tests in `source`. The circuit board is in [`pcb`](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
