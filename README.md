# The Game Timer Box

The simple game timer box based on Arduino and HSM logic.

The code is distributed under the GNU Public License (version 3).

## The Software

The box is programmed by this HSM diagram (`diagrams/hsm-box.graphml`):

![HSM diagram](diagrams/hsm.png)

The program is generated from the diagram by the `hsm-to-c` tool and runs on
the C HSM dispatcher `hsm-dispatcher-c`. The diagram calls the functions of the
box HAL and reacts to its events:

```
 hal/include/*.h          the C interface the diagram uses: hal_led_*, hal_display_*,
                          hal_audio_*, the KEY_* events of the buttons
 hal/ArduinoUno/          the HAL of the box: the LEDs, the LCD, the speaker, the buttons;
                          errors.c shows an error of the dispatcher and stops the box
 hal/LinuxConsole/        the test HAL: the calls printed, the keys typed in the console
 hal/<platform>.json      the HAL description read by hsm-to-c, the parameters of the
                          modules: the pins, the LCD address, the debounce time
```

The wiring of the box is in the diagram: a `CGML_COMPONENT` comment of a
module sets its parameters, and `hsm-to-c` writes them into the generated
`cyb_config.h` the HAL includes. CyberiadaPro shows the comments in the element tree and the
properties (on the canvas: View > Component comments):

```
 CGML_COMPONENT buttons          cyb_config.h
 type/ buttons                   #define BOX_PIN_BUTTON_RED 5
 pinRed/ 5                       #define BOX_PIN_BUTTON_GREEN 6
 pinGreen/ 6                     ...
 ...                             #define BOX_BUTTON_DEBOUNCE_MS 50UL   (the default)
```

| Component | Parameter | Pin, value |
|---|---|---|
| `light` | `pinRed`, `pinGreen` | the LEDs: D2, D4 |
| `audio` | `pin`, `pinPower` | the sound player: D3, its power D10 |
| `buttons` | `pinRed`, `pinGreen`, `pinOk`, `pinLeft`, `pinRight` | D5, D6, D7, D8, D9 |
| `buttons` | `debounceMs` | 50 ms by default |
| `display` | `address` | the I2C address of the LCD: 0x27 (PCF8574), 0x3F (PCF8574A) |

The pins have no defaults: a diagram of the box must set them. On the Linux
console the pins are left out, the test HAL has none.

The timer and the `TIME_TICK_1S`, `TIMER_ELAPSED` events come from the platform
HAL of `hsm-to-c`. Build and upload the program, or export it for the Arduino
IDE (the LCD library copied into the sketch):

    hsmc-build diagrams/hsm-box.graphml                        # build/ArduinoUno/hsm-box
    hsmc-build diagrams/hsm-box.graphml --upload               # the Uno found on USB
    hsmc-build diagrams/hsm-box.graphml --upload --port /dev/ttyACM0
    hsmc-export diagrams/hsm-box.graphml ~/Arduino             # ~/Arduino/hsm-box/hsm-box.ino

Test the diagram on the Linux console: the keys are typed as the event names,
`+N` advances the clock by N ms:

    hsmc-build --platform LinuxConsole diagrams/hsm-box.graphml --run
    test/run.sh                                                # the scenarios

In CyberiadaPro the `hsm-to-c` plugin does the same on the open diagram:

| Action | Does |
|---|---|
| Check the code | compiles the code of the diagram, the mistakes marked on the elements |
| Build the program... | builds the sketch, the compiler errors marked on the elements |
| Upload to the controller... | builds and uploads, the port of the connected Uno detected |
| Export for the Arduino IDE... | writes the sketch folder with the LCD library, ready for the IDE 1.8 or 2.x |
| Run on the console... | runs the box on the console step by step: the key events posted, the clock stepped, the active states marked; the HAL calls in the output |
| Run a scenario on the console... | runs a scenario file, e.g. `test/game.in` |

The hand-written program of the earlier version is kept in `old`.

## The Hardware

The box contains buttons, LEDs, small LCD, and simple sound player:

![Outside view](hardware/box-outside.jpg)

The hardware is based on Arduino controller:

![Inside view](hardware/box-inside.jpg)

The electric circuit diagram will be published soon.

## Requirements

* hsm-to-c and hsm-dispatcher-c: https://github.com/dralex/hsm-to-c/ (after
  0.1.0: the component parameters)
* the Arduino Uno toolchain, either of (taken by `hsmc-build` as found):
  * arduino-cli with the `arduino:avr` core;
  * the Ubuntu packages (20.04 and later):
    `sudo apt install make gcc-avr avr-libc avrdude arduino-core-avr`
    (`arduino-core` on 20.04)
* LCD library: https://github.com/blackhack/LCD_I2C/ (`arduino-cli lib install LCD_I2C`,
  the Library Manager of the Arduino IDE, or unpacked into `~/Arduino/libraries`)
* the user in the group `dialout` for the upload
