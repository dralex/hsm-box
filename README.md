# The Game Timer Box

The simple game timer box based on Arduino and HSM logic. The repository is a Cyberiada
project: [CYBERIADA.md](CYBERIADA.md) links the architecture of the box, its program and its
values.

The code is distributed under the GNU Public License (version 3).

## The Software

The box is programmed by this HSM diagram (`diagrams/hsm-box.graphml`):

![HSM diagram](diagrams/hsm.png)

The program is generated from the diagram by the `hsm-to-c` tool and runs on
the C HSM dispatcher `hsm-dispatcher-c`. The parts of the box are declared in the
diagram by `CGML_COMPONENT` comments: each one is an instance of a driver, its id
the name the actions call and the events come from:

```
 CGML_COMPONENT keyOk        the button driver of hsm-to-c: the event keyOk.DOWN
 type/ button                (the key pressed), keyOk.pressed() in the code
 pin/ 7
 activeHigh/ 1               the keys are pulled down outside, pressed high
 stableMs/ 50                the debounce

 CGML_COMPONENT speaker      the speaker driver of the box (hal/): speaker.on(),
 type/ speaker               speaker.tone(period_us, ms), speaker.off()
 pin/ 3
 powerPin/ 10
```

| Instance | Driver | Pins, values |
|---|---|---|
| `keyRed`, `keyGreen`, `keyOk`, `keyLeft`, `keyRight` | `button` | D5, D6, D7, D8, D9; pressed high, 50 ms debounce |
| `ledRed`, `ledGreen` | `led` | D2, D4 |
| `display` | `lcd1602-i2c` | the I2C address 0x27 (PCF8574; 0x3F for PCF8574A) |
| `speaker` | `speaker` (the box) | the square wave on D3, the amplifier powered by D10 |
| `constants` | | `TIME_LIMIT_S`: the longest match, 3300 s |

The screens of the display and the melodies are functions of the Global
Initialization comment over `display.print()` and `speaker.tone()`. The box
HAL keeps what the platform lacks:

```
 hal/include/speaker.h    the speaker driver: the configuration of an instance, the calls
 hal/ArduinoUno/          speaker.c: the square wave; errors.c: an error of the
                          dispatcher shown on the display, the LEDs blink, the box stops
 hal/LinuxConsole/        speaker.c: the notes printed
 hal/<platform>.json      the HAL description read by hsm-to-c: the speaker driver, the
                          errors module
```

CyberiadaPro shows the component comments in the element tree and the
properties (on the canvas: View > Component comments).

The clock (`TIME_TICK_1S`) and the timer part (`CGML_COMPONENT timer`, `timer.start()`,
`timer.ELAPSED`) come from the platform HAL of `hsm-to-c`. Build and upload the program, or export it for the Arduino
IDE (the LCD library copied into the sketch):

    hsmc-build diagrams/hsm-box.graphml                        # build/ArduinoUno/hsm-box
    hsmc-build diagrams/hsm-box.graphml --upload               # the Uno found on USB
    hsmc-build diagrams/hsm-box.graphml --upload --port /dev/ttyACM0
    hsmc-export diagrams/hsm-box.graphml ~/Arduino             # ~/Arduino/hsm-box/hsm-box.ino

Test the diagram on the Linux console: an event is typed by its name
(`keyOk.DOWN`), `@keyOk 1` and `@keyOk 0` press and release a key through its
driver, `+N` advances the clock by N ms; the display prints its changed rows,
the LEDs and the speaker their changes:

    hsmc-build --platform LinuxConsole diagrams/hsm-box.graphml --run
    test/run.sh                                                # the scenarios

In CyberiadaPro the `hsm-to-c` plugin does the same on the open diagram:

| Action | Does |
|---|---|
| Check the code | compiles the code of the diagram, the mistakes marked on the elements |
| Build the program... | builds the sketch, the compiler errors marked on the elements |
| Upload to the controller... | builds and uploads, the port of the connected Uno detected |
| Export for the Arduino IDE... | writes the sketch folder with the LCD library, ready for the IDE 1.8 or 2.x |
| Run on the console... | runs the box on the console step by step: the key events posted, the clock stepped, the active states marked; the display, the LEDs and the speaker in the output |
| Run a scenario on the console... | runs a scenario file, e.g. `test/game.in` |

The hand-written program of the earlier version is kept in `old`.

## The Hardware

The box contains buttons, LEDs, small LCD, and a speaker:

![Outside view](hardware/box-outside.jpg)

The hardware is based on Arduino controller:

![Inside view](hardware/box-inside.jpg)

The electric circuit diagram will be published soon.

## Requirements

* hsm-to-c and hsm-dispatcher-c: https://github.com/dralex/hsm-to-c/ (after
  0.1.0: the part drivers and their instances)
* the Arduino Uno toolchain, either of (taken by `hsmc-build` as found):
  * arduino-cli with the `arduino:avr` core;
  * the Ubuntu packages (20.04 and later):
    `sudo apt install make gcc-avr avr-libc avrdude arduino-core-avr`
    (`arduino-core` on 20.04)
* LCD library: https://github.com/blackhack/LCD_I2C/ (`arduino-cli lib install LCD_I2C`,
  the Library Manager of the Arduino IDE, or unpacked into `~/Arduino/libraries`)
* the user in the group `dialout` for the upload
