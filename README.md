# KUKA ROBOT FIREWORK 2027

**ESP32-powered DIY robot dance platform with a 43-pixel RGBW light show, smartphone control and a New Year's countdown.**

![Actual Lifehackstogo prototype during the New Year's light show](assets/project.jpg)

A Lifehackstogo electronics project: a small KUKA robot model mounted on a motorized cardboard platform, illuminated by an addressable RGBW strip and controlled from a phone via local Wi-Fi. All electronics were assembled on a solderless breadboard. This is a hobby demonstration, not an industrial robot controller.

## Features

- ESP32 Wi-Fi access point and integrated browser-based neon dashboard
- 35-second show with a 10-second countdown, rocket chase, fireworks, party mode and golden finale
- 43 individually addressable RGBW pixels (GRBW, 800 kHz in the supplied firmware)
- Red and green robot-head LEDs
- Optional alternating stepper motion, with acceleration and limited software travel
- Two built-in browser synthesizer modes (128 and 140 BPM), plus local audio-file playback with adjustable BPM and start offset
- Browser audio equalizer, animated fireworks, start/stop controls and brightness adjustment (5–25%)

## Hardware

| Component | Quantity | Notes |
| --- | ---: | --- |
| ESP32 DevKit | 1 | Wi-Fi access point |
| Stepper motor and suitable driver | 1 each | Original prototype uses an L293D-based driver; check motor and driver ratings |
| Addressable 5 V RGBW strip | 43 pixels | Verify exact part type, color order and current requirement |
| Red and green LED | 1 each | Each with its own suitable current-limiting resistor |
| RGBW data-line resistor | 1 | 330 Ω in the prototype |
| Regulated power supplies | As required | 5 V for the 5 V strip; motor supply must match the motor/driver |
| Circular cardboard platform | 1 | Robot model mounted securely; allow movement without cable strain |
| Solderless breadboard, jumper wires and mounting hardware | As required | The prototype was assembled on a breadboard |

See [hardware connections and safety notes](docs/HARDWARE.md) before powering the hardware.

### Wiring diagram

![Breadboard wiring diagram](docs/WIRING_DIAGRAM.png)

The resistor banks and decoupling capacitors are adapted from the earlier Dance Radar motor circuit; confirm the exact values, motor connections and supply arrangement on your own build.

## Firmware and installation

1. Install the Arduino IDE, ESP32 board support and the **Adafruit NeoPixel** library using the library manager.
2. Open `KUKA_ROBOT_FIREWORK_2027/KUKA_ROBOT_FIREWORK_2027.ino`.
3. Select the matching ESP32 board and serial port. Upload the sketch.
4. Connect your smartphone to the ESP32 access point:
   - Network: `FIREWORK-2027`
   - Demo password: `20272027` (change it in the source before use outside a controlled demonstration)
5. Open `http://192.168.4.1/` in your phone browser (or use the IP printed in the serial monitor at 115200 baud).
6. Choose a music mode and set the brightness. Enable the MOTOR checkbox only when the platform, wiring and driver have been checked.
7. Tap **START SHOW**. Use **STOP / RESET** to stop the demonstration.

No separate HTML upload or web server is required: the full web interface is embedded in the Arduino sketch.

### Local music playback

Choose **NEON CITY**, select your own authorized audio file from the phone and enter its BPM and starting offset. The selected file must contain at least 25 seconds after that offset. Audio is played by the smartphone itself, not by the ESP32; this repository does not include any third-party MP3s.

The light effects and head LEDs follow the selected BPM and the show timer. The motor uses its own timed step sequence and acceleration profile, rather than precise beat detection or closed-loop positioning. The equalizer visualizes the browser audio.

## Show timeline

| Time | Phase |
| --- | --- |
| 0–10 s | Countdown |
| 10–15 s | Neon rocket launch |
| 15–23 s | Firework explosions |
| 23–30 s | Party mode / beat drop |
| 30–35 s | Golden grand finale |
| After 35 s | Motor stops, golden LEDs and New Year greeting remain |

## Repository structure

- `KUKA_ROBOT_FIREWORK_2027/KUKA_ROBOT_FIREWORK_2027.ino` — original FIREWORK 2027 V5 NEON FESTIVAL sketch, including web interface
- `docs/HARDWARE.md` — GPIO mapping, supply and motion notes
- `docs/WIRING_DIAGRAM.png` — annotated functional breadboard wiring diagram
- `assets/project.jpg` — actual prototype photo from the project video
- `README.md` — this guide

## Project status

Prototype completed and demonstrated on 31 December 2026. The supplied V5 sketch is preserved unchanged; the project package has not been independently compiled or electrically validated.

## Credits

Lifehackstogo — DIY electronics, ESP32, robotics and maker projects.

The KUKA robot model is used as a display prop. This is an independent hobby project and is not affiliated with KUKA.

**Happy New Year 2027!**
