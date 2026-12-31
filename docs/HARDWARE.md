# Hardware connections — FIREWORK 2027 V5

The GPIO assignments in this document come directly from the supplied firmware. The prototype was assembled entirely on a solderless breadboard using jumper wires. This is a functional pin and connection reference, not a verified photograph-based breadboard layout. The exact breadboard rows, motor coil pinout and driver supply/current ratings must be checked against the actual hardware before copying the build.

## ESP32 GPIO assignments

| ESP32 GPIO | Firmware name | Function |
| --- | --- | --- |
| 16 | IN1 | Motor driver input 1 |
| 17 | IN2 | Motor driver input 2 |
| 18 | IN3 | Motor driver input 3 |
| 19 | IN4 | Motor driver input 4 |
| 25 | HEAD_RED | Red LED via a suitable series resistor |
| 26 | LED_PIN | RGBW strip DIN via 330 Ω series resistor; verify voltage compatibility |
| 27 | HEAD_GREEN | Green LED via a suitable series resistor |

GPIO21 and GPIO22 are not used in this version. No OLED or laser is required.

The 43-pixel strip is configured as `NEO_GRBW + NEO_KHZ800`, i.e. four channels per pixel. If you have an RGB-only strip, do not assume the same firmware configuration is compatible.

## Wiring diagram

![Breadboard wiring diagram](WIRING_DIAGRAM.png)

The motor circuit is based on the earlier Dance Radar plan: GPIO16/17/18/19 to L293D inputs 2/7/10/15, with outputs 3/6 and 11/14 driving the two motor windings. The earlier resistor-bank design used four 47 Ω resistors in parallel with an optional fifth (9.4 Ω per bank with five fitted). The diagram depicts five in each bank; verify the installed count. The earlier plan shows two 100 nF decoupling capacitors, one on the motor rail (pin 8 to ground) and one on the logic rail (pin 16 to ground). The user reported a separate 6 V motor rail for this build; validate winding current, resistor power and driver temperature before applying power. The L293D is rated for 600 mA per channel (see [Texas Instruments L293D datasheet](https://www.ti.com/lit/ds/symlink/l293d.pdf)).

## Supplies and protection

- Use the actual motor's rated voltage and a motor driver rated for the winding current. The original build used a separate motor supply, but the firmware cannot establish a safe voltage or current for another motor.
- A 5 V RGBW strip must be supplied with a regulated 5 V power source of adequate current capacity. Do not apply 6 V to the 5 V strip or feed the strip's load through an ESP32 GPIO.
- Connect signal grounds together as required by the motor driver and LED strip. Confirm polarity and driver pinout before applying power. Do not connect separate positive supply rails together.
- Use an appropriate 3.3 V-to-5 V data level shifter if the strip input does not reliably recognize 3.3 V signals. Use suitable decoupling and cable strain relief.
- Fit a separate series resistor to each head LED. Confirm its polarity and current rating.
- Do not drive the motor coils directly from the ESP32. Verify driver enable inputs, coil pairing, and current/thermal ratings against the actual driver and motor documentation.

## Movement

The code reverses direction at a software position limit of ±33 steps, with a timed acceleration ramp. This is not a measured angle limit or a homing system. The motor remains disabled during the countdown and outside the running show. At stop it de-energizes the outputs; this is not an emergency stop or a holding brake.

Check the platform can move freely, secure the model, and allow sufficient cable slack in both directions. Do not let cables wrap around the shaft. Test with the model removed and the motor disabled at first. Supervise the prototype while it is powered; stop immediately if the motor stalls, the driver overheats, or cables bind.

## Verification before building

- Verify breadboard rows, power-rail connections and jumper routing against the actual prototype.
- Confirm supply voltages and available current under load.
- Confirm all driver and motor connections against their datasheets.
- Start with a low LED brightness and test LED and motor functions individually.

The original sketch remains unchanged. This document deliberately does not invent the exact breadboard row positions or physical wiring details that are absent from the source code.
