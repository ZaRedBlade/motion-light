# Motion Light (ESP32 / Arduino, PIR + relay)

A relay that switches a light on when someone walks past, and only when it is dark. One PIR sensor,
one relay module, one LDR, no cloud and no app.

This is the code for the EngTecks project video. Every drawing in that video is a drawing, not a
photograph; the wiring below is what the code expects.

## What you need

- ESP32 DevKit v1 (30-pin) **or** Arduino Uno / Nano
- 1x HC-SR501 PIR sensor
- 1x relay module (5 V, optically isolated if you can)
- 1x LDR with a 10 kOhm resistor
- 5 V supply that can feed the relay coil
- A lamp you are happy to switch from a relay, never mains wiring unless you know what you are doing

## Pins: ESP32

| Signal | ESP32 pin | Notes |
| --- | --- | --- |
| PIR output | GPIO27 | 3.3 V logic out of the HC-SR501 |
| Relay IN | GPIO26 | most modules are active LOW |
| LDR | GPIO34 | ADC1, input only |
| Status LED | GPIO2 | on-board LED mirrors the relay |

## Pins: Arduino Uno / Nano

| Signal | Arduino pin | Notes |
| --- | --- | --- |
| PIR output | D2 | |
| Relay IN | D7 | |
| LDR | A0 | 10-bit ADC |
| Status LED | D13 | on-board LED mirrors the relay |

## Wiring the LDR

```
3V3 (ESP32) or 5V (Arduino) ---- LDR ----+---- 10k ---- GND
                                         |
                                    to GPIO34 / A0
```

The reading falls when it gets dark. `NIGHT_THRESHOLD` is the value below which the code treats the
room as dark; read your own numbers on the serial monitor at dusk and set it there.

## Which line to change

| What you want to change | File | Line to edit |
| --- | --- | --- |
| How long the light stays on | both sketches | `const int HOLD_SECONDS = 60;` |
| How dark it has to be | `motion_light_esp32.ino` | `const int NIGHT_THRESHOLD = 900;` (0-4095) |
| How dark it has to be | `motion_light_uno.ino` | `const int NIGHT_THRESHOLD = 220;` (0-1023) |
| Relay that switches on when the pin goes HIGH | both | `const bool RELAY_ACTIVE_LOW = false;` |
| Pins | both | the `PIN_*` block at the top |

The two sketches differ in the ADC scale, exactly like the solar tracker: 12 bit on the ESP32 and
10 bit on the Uno, which is why the night threshold is a different number on each board.

## The PIR warm-up

The HC-SR501 sends false triggers for about thirty seconds after power up. The sketch waits
`WARMUP_SECONDS` before it starts reacting, so the light does not come on by itself every time you
power the board.

## Upload

ESP32: Arduino IDE -> Boards Manager -> install `esp32`; open `motion_light_esp32.ino`, select your
board, upload. No extra library.

Arduino: open `motion_light_uno.ino`, select Uno, upload. No extra library.

## Serial output

```
motion: light on
hold expired: light off
```

## License

MIT, see `LICENSE`.
