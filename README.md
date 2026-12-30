# Esp8266-Led-Code - Multi-Pattern LED Controller

This Arduino C++ project drives six LEDs connected to an ESP8266 microcontroller (`D2`, `D3`, `D5`, `D6`, `D7`, and `D8`) through five rotating light animations, automatically switching patterns every 2.5 seconds using non-blocking `millis()` timing.

# Features

- **Five rotating LED animations:** Cycles smoothly across sequential chase, all-LED blink, bounce, alternating even/odd, and progressive fill-and-clear patterns.
- **Non-blocking `millis()` timing:** Avoids `delay()` calls so mode switching and step intervals stay responsive.
- **Configurable speed constants:** Adjust `blinkIntervalMs` (100 ms), `allBlinkIntervalMs` (250 ms), and `switchIntervalMs` (2500 ms) in one place.
- **Automatic pin-count calculation:** Uses `sizeof` so array edits automatically update `numPins`.
- **Safe ESP8266 pin selection:** Excludes `D1` and skips `D4` in the active array to fit board wiring constraints.
- **Clean state reset on switch:** Turns all LEDs `LOW` and resets indices and direction whenever a new mode starts.
- **Sequential chase mode (Mode 0):** Moves a single active LED forward across the array.
- **Synchronized flash mode (Mode 1):** Toggles all six LEDs together at a steady cadence.
- **Knight-Rider bounce mode (Mode 2):** Reverses direction at both ends of the LED array.
- **Alternating parity & fill modes (Modes 3–4):** Combines staggered even/odd blinking with cumulative bar-graph lighting.

# Setup

## Wiring Connections

- Connect each LED's anode (longer leg) to one series resistor (**220 Ω–330 Ω**), then to **D2**, **D3**, **D5**, **D6**, **D7**, or **D8** on the ESP8266 board.
- Connect every LED's cathode (shorter leg) to common **GND**.
- Keep **D1** disconnected and leave **D4** unmapped in the active pin array as configured in the sketch.

## Opening and Flashing the Code

1. Clone or download the `Esp8266-Led-Code` repository and open `firmware/Esp8266-Led-Code/Esp8266-Led-Code.ino` in the Arduino IDE.
2. Install the ESP8266 board package if you have not already, then select your board (for example, NodeMCU 1.0 / ESP-12E Module) and the matching `COM` port.
3. Click **Verify** to confirm there are no compile errors, then click **Upload** to flash the sketch.

# Parts

- **ESP8266 development board** (such as NodeMCU 1.0 / ESP-12E)
- **6× LEDs** (any color)
- **6× current-limiting resistors** (220 Ω–330 Ω recommended)
- **Breadboard and jumper wires**
- **USB data cable** and computer with Arduino IDE

# My Idea

I wanted a compact, repeatable LED controller for an ESP8266 that could showcase multiple lighting moods without needing buttons or external libraries. Starting from a simple single-pin chase, I layered in synchronized flashing, bouncing, alternating parity, and progressive fill animations on a fixed 2.5-second rotation so a single board can demo several effects back-to-back.

# AI Usage

I never shipped a hardware project before, So I dont know about its requirements. I asked Gemini to tell me what I need in Hardware project for Hackclub, It said to add bom.csv and wiring in Readme. I have added them. But there is no AI coding, I dont know why hackatime is showing 2 minutes, I asked in help too. But its still 2-3% of my time, so I hope it will be accepted.

# Struggles

The hardest part was keeping the Git diff clean while moving from blocking `delay()` loops to `millis()` state tracking; early renames like `pins` and `count` caused noisy line changes across the file. Tuning the 100 ms / 250 ms step speeds against the 2500 ms switch window also took a few iterations so animations felt distinct without cutting off too abruptly.

# Demo

For watching the demo, go to - https://youtu.be/5vFjRQhyVY8
# Image

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/679838d8-e8da-48ce-ba5e-d2a62f4d0d5e" />


# Thank you

Thank you for reviewing this project—bye for now, and feel free to reach out if you try out the animations or have feedback!
