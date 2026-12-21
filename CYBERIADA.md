# The Game Timer Box

The timer of a two-team game on Arduino Uno: the teams take the control with their keys, the
box counts the time each one holds it during the match and shows the winner. Five keys, two
LEDs, a 16x2 display and a speaker.

* [The box on Arduino Uno](hsm-box-blocks.graphml "architecture") – the block diagram: the
  keys on D5-D9, the LEDs on D2 and D4, the display on I2C, the speaker on D3 powered by D10,
  the timer of the board
* [The circuit of the box](hsm-box-arch.graphml "architecture") – refines the block diagram:
  the keys to 5 V, the cathodes of the LEDs to the ground, the display on A4 and A5
* [The box program](diagrams/hsm-box.graphml "program") – the setup, the match, the final;
  the screens and the melodies
* [The values](data.json "data") – the match length, its limit, the times of the teams
* [The README](README.md) – the build, the console run, the tests
* [The first program](old/box.ino) – the hand-written program before hsm-to-c, kept as it was

```
 hsm-box-blocks.graphml ── the parts, their pins, run/ ──► diagrams/hsm-box.graphml ── hsm-to-c ──► Uno
   ▲ refines/                                               CGML_COMPONENT keyOk, speaker, timer, constants
 hsm-box-arch.graphml ── the wires: activeHigh/ 1 ─────────►
 data.json ── TIME_LIMIT_S/ 3300 ──────────────────────────►
```

The keys and the speaker driver need the project HAL `hal/` (the `speaker` driver); the
active level of the keys (`activeHigh/ 1`) follows from their wires to 5 V in the circuit; the
values the architecture does not give (`stableMs/ 50`) are the lines of the program.
