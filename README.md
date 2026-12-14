# Arduino UV Exposure Meter with Servo Dial Gauge

![The finished UV meter: servo pointer over a green and red dial, OLED gauge below](images/cover.jpg)

A hand-held meter that shows how strong the sunlight's UV is right now. An ML8511 UV sensor sits behind a window in the front, an Arduino Uno reads it, and a servo swings a pointer over a painted green and red dial that stays readable in bright sun. A small OLED draws the same reading as a gauge with a percentage and LOW, MEDIUM or HIGH. It runs from a USB power bank and fits in your hand. The reading is relative to the light the meter saw when it started, so treat it as a hobby indicator for comparing times of day, not as a calibrated UV index instrument or sun-safety advice.

Remix of [Build a Real-Time UV Exposure Meter With Arduino](https://www.instructables.com/Build-a-Real-Time-UV-Exposure-Meter-With-Arduino/) by CrazyScience, updated/refurbished for modern use. Print files unchanged.

## Install and build guide

Everything the guide refers to is in this repository: the sketch `uvmeter.ino` in `source/upstream/files/`, and the three print files in `print-files/`.

A hand-held meter for sunlight UV. A GY-8511 (ML8511) UV sensor feeds an Arduino Uno. The Uno swings a servo pointer
over a painted green/red dial and draws a small gauge on a 0.91 inch OLED, with a 0-100 % reading and LOW, MEDIUM or
HIGH. It runs from a USB power bank, so you can carry it outside.

Read this first: the meter shows a relative reading, 0-100 % of the sensor range above the light level it saw when it
started. It is not a calibrated UV index meter and not a safety instrument. Use a weather service UV index forecast and
normal sun protection, not this meter, to decide how long you stay in the sun.

Design: Build a Real-Time UV Exposure Meter With Arduino by CrazyScience, CC BY-NC-SA 4.0 —
https://www.instructables.com/Build-a-Real-Time-UV-Exposure-Meter-With-Arduino/ . This guide and parts list were
written by Hawkridge; the print files and the sketch are unchanged. This remix has not been built and tested by
Hawkridge yet.

### What you need

The Bill of Material lists every part with a link. In short:

- An Arduino Uno R3 compatible board (ATmega328P) with its USB cable.
- A GY-8511 UV sensor module (ML8511, 5 pins: VIN, 3V3, GND, OUT, EN).
- An SG90 9 g micro servo, the 180 degree positional type (not the 360 degree continuous type).
- A 0.91 inch 128 x 32 I2C OLED (SSD1306, 4 pins, address 0x3C).
- Dupont jumper wires (male-female and male-male), PLA filament, super glue, double-sided foam tape, and red and green
  acrylic paint.
- Tools: a 3D printer, a soldering iron (for the sensor header), a small brush, a lighter or hot-air tool for the
  pointer tip, and a USB power bank to carry the meter outside.

### 1. Upload the sketch first

Load the program before anything goes into the case, so you can test each module on the bench.

1. Install the Arduino IDE (version 2.x).
2. In Library Manager, install **Adafruit SSD1306** and **Adafruit GFX Library** (accept the dependencies it offers).
   The **Servo** library ships with the IDE.
3. Open `uvmeter.ino` from the GitHub repository (folder `source/upstream/files/`).
4. Select **Arduino Uno** and its port, then upload.

What the sketch does:

- On start it shows "UV METER / READY" for 2 s, then "Calibrating..." while it averages 50 sensor readings. That
  average becomes the zero point.
- Every 120 ms it reads the sensor on A0, subtracts the zero point and scales 0-500 counts to 0-100 %.
- The servo turns 0-180 degrees for 0-100 %. The OLED draws a half-circle gauge with the needle, the percentage and LOW
  (under 30 %), MEDIUM (30-69 %) or HIGH (70 % and up).

### 2. Print the parts

Three parts, no supports, no raft. PLA at 0.2 mm layers is fine.

- `base holder.stl` — the base. It holds the Uno.
- `lid.stl` — the lid. It holds the OLED, the UV sensor and the servo.
- `dia.stl` — the dial arc that sits behind the pointer. Print it in white so the paint shows.

Different colours for the three parts look good, but any colour works.

### 3. Prepare the modules

1. Solder the header pins to the GY-8511 if they came loose.
2. Join the sensor's **EN** pin to its **3V3** pin. A short female-female jumper or a small solder bridge works. The
   ML8511 only measures when EN is high; on the 5-pin module this is the easy way to hold it on.
3. Check the OLED pin order printed on its board (GND, VCC, SCL, SDA on most 0.91 inch boards).

### 4. Wiring

All three modules connect straight to the Uno. The Uno has only one 5 V pin on the header, so the servo takes its 5 V from
the 6-pin ICSP header next to the ATmega chip (pin 2, the 5 V pin; pin 6 is GND).

| Module pin | Uno pin | Wire |
|---|---|---|
| OLED GND | GND | male-female |
| OLED VCC | 3.3V | male-female |
| OLED SCL | A5 | male-female |
| OLED SDA | A4 | male-female |
| UV sensor VIN | 5V | male-female |
| UV sensor GND | GND | male-female |
| UV sensor OUT | A0 | male-female |
| UV sensor EN | sensor 3V3 pin (on the module) | jumper or solder bridge |
| Servo brown (GND) | GND | male-male |
| Servo orange (signal) | D9 | male-male |
| Servo red (5 V) | ICSP pin 2 (5 V) | male-female |

Leave the sensor's 3V3 pin unconnected to the Uno: it is the output of the module's own regulator.

### 5. Bench test

1. Plug the Uno into your computer or a power bank.
2. You should see "UV METER / READY", then "Calibrating...", then the gauge.
3. Indoors the reading should sit near 0 % and the servo near its start position. Shine a UV torch or take the sensor
   to a sunny window: the reading and the servo should rise.

If the OLED stays dark, see Troubleshooting before you close the case.

### 6. Fit the electronics

1. Stick the Uno into the base with double-sided foam tape (or a little hot glue; let it cool a bit first so it does not
   soften the PLA). Place it so you can still plug its USB cable in once the lid is on.
2. Fit the UV sensor behind the round window in the lid, facing out, and the OLED behind the rectangular window. Fix
   the servo on the outside face of the lid next to the OLED window, as in the upstream photos, with its shaft where
   the dial will sit. Hold each one with foam tape or a drop of glue.
3. Fold the jumper wires into the base so nothing presses on the board.
4. Put the lid on the base and glue the joint with a thin line of super glue. Press for a minute.

### 7. Paint and fit the dial

1. Check the turning direction first. Start the meter indoors, then take the sensor to a sunny window or shine a UV
   torch on it, and watch the bare servo shaft. Seen from the front, an SG90 normally turns from right to left (over
   the top) as the reading rises, so 0 % is the right end of the dial. This matches the upstream photos.
2. Paint the low (start) end of the white arc green, about 40 % of the half circle, and the rest red, about 60 %.
   With a normal SG90 that is green on the right and red on the left. You can move the border to suit your own
   readings.
3. When the paint is dry, glue the arc behind the servo, centred on the shaft.
4. Make the pointer: cut a 2 cm piece of PLA filament, warm one end and press it flat, then glue the flat end to a
   servo horn.
5. Restart the meter indoors so the servo goes to its start position (0 %), then push the horn on so the pointer sits
   at the green end of the arc. In UV light the pointer should swing up and over towards the red zone.

### 8. Use it

1. Connect the Uno to a power bank with its USB cable.
2. Start the meter in the shade or indoors: the first 2-3 seconds set the zero point, so do not start it in direct sun.
3. Take it out into the light. Hold the sensor window towards the sky and read the dial or the OLED.
4. To set a new zero point, unplug it and start it again in the shade.

Readings change with the time of day, the season, clouds and where you live. Compare them with a weather service UV
forecast if you want to get a feel for your own scale.

### Troubleshooting

- **OLED stays dark.** Check SDA on A4 and SCL on A5. Check VCC and GND are not swapped. The sketch expects address
  0x3C; most 0.91 inch boards use it. If yours has a different address printed on the back, change `0x3C` in the
  sketch.
- **The reading is always 0 %.** EN is not tied to 3V3, OUT is not on A0, or the meter was started in bright light
  (the zero point is too high). Restart it in the shade.
- **The reading jumps to 100 % indoors.** OUT may be loose (a floating A0 reads random values). Push the jumper home.
- **The servo jitters or the Uno resets when the servo moves.** Use a power bank or USB port that gives at least 1 A,
  and a short, good USB cable.
- **The pointer does not reach the ends of the arc.** Re-seat the horn one tooth further round, with the meter on and
  reading 0 %.
- **Upload fails.** Pick the right port and board; close any serial monitor that holds the port.

## Bill of Material and build guide (PDF)

- **Bill of Material (web page):** [open in the browser](https://toolknox.github.io/hawkridge-arduino-uv-index-meter-servo-gauge/bill-of-material.html) - click straight through to each part.
- More Hawkridge builds: [browse every project with its parts list](https://toolknox.github.io/?utm_source=github&utm_medium=readme&utm_campaign=arduino-uv-index-meter-servo-gauge)
- [Bill of Material (PDF)](docs/Arduino%20UV%20Exposure%20Meter%20with%20Servo%20Dial%20Gauge%20-%20remix%20-%20Bill%20of%20Material.pdf) - every part to buy, with shop links.
- [Build Guide (PDF)](docs/Arduino%20UV%20Exposure%20Meter%20with%20Servo%20Dial%20Gauge%20-%20remix%20-%20Build%20Guide.pdf)

## Repository contents

- `print-files/` - the 3 print files (STL): base, lid and dial arc, unchanged from the original.
- `source/upstream/` - the files attached to the original Instructable (`ECX4H4PMMJNP6G7, modified 2026-03-25`): the STL files and the sketch `uvmeter.ino` in `files/`, and the author's photos in `images/`.
- `docs/` - this build guide as Markdown and PDF, the Bill of Material PDF, the upstream file manifest with hashes, the Instructable record and its licence record.
- `images/` - cover image.

## Credits and license

Original design, files and photos: CrazyScience, Build a Real-Time UV Exposure Meter With Arduino - https://www.instructables.com/Build-a-Real-Time-UV-Exposure-Meter-With-Arduino/ (Instructable `ECX4H4PMMJNP6G7, modified 2026-03-25`).

Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International (CC BY-NC-SA 4.0) - see `LICENSE.md`. The original Instructable, its print files, sketch and photos were published by CrazyScience under CC BY-NC-SA 4.0 (Instructables licence record in `docs/upstream-license.txt`). This remix is shared under the same licence: credit the original author, non-commercial use only, and share changes under the same terms.

Changes in this repository: a new build guide (upload first, printing, module preparation with the sensor-enable fix for the GY-8511 board, a wiring table that fits the Uno header pins, bench test, assembly, dial painting and pointer direction, use and troubleshooting) and a Bill of Material with current parts. Print files and sketch unchanged.
