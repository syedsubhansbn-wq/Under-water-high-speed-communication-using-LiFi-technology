# Underwater High-Speed Communication Using LiFi Technology

An Arduino-based proof-of-concept for underwater data transfer using Light
Fidelity (LiFi) — an IR LED encodes real-time ultrasonic sensor data (Sony
IR protocol) and transmits it through water to a receiver that decodes and
displays it on an LCD.

Final-year mini-project (ECE, JNN College of Engineering, Shimoga, VTU —
Dec 2024), guided by Dr. Shwetha H R.

## Why LiFi, and why underwater?

WiFi and RF-based communication suffer from congestion, interference, and
— underwater specifically — severe signal attenuation, since radio and
acoustic waves don't travel well through water. LiFi uses visible/IR light
instead of radio frequency, which means:
- No RF interference (useful in hospitals, defense, and underwater settings)
- License-free spectrum, effectively free to use
- Naturally line-of-sight and directional — harder to intercept

This project tests whether a simple IR-LED-based LiFi link can reliably
transfer sensor data between two systems separated by a body of water.

## System overview

```
SYSTEM 1 (Tx) — underwater          SYSTEM 2 (Rx) — surface
┌─────────────────────┐             ┌─────────────────────┐
│ Ultrasonic Sensor    │             │  IR Sensor (TSOP)    │
│        ↓             │   IR light   │        ↓             │
│   Arduino Uno #1     │ ───through─→ │   Arduino Uno #2     │
│        ↓             │    water     │        ↓             │
│      IR LED           │             │  16x2 I2C LCD        │
└─────────────────────┘             └─────────────────────┘
```

1. The **transmitter** (System 1, underwater) reads distance from an
   ultrasonic sensor (HC-SR04).
2. The Arduino converts that distance to binary and sends it via the **IR
   LED**, using the Sony IR protocol (12-bit), which toggles the LED on/off
   at high speed.
3. Light travels through the water to the **receiver** (System 2, on the
   surface), where a **TSOP IR receiver** picks it up.
4. The receiving Arduino decodes the signal and displays the distance on a
   **16x2 LCD** (via an I2C converter module).

## Hardware used

| Component | Role |
|---|---|
| Arduino Uno ×2 | Core controller for Tx and Rx |
| HC-SR04 Ultrasonic Sensor | Obstacle/distance sensing (Tx side) |
| IR LED | Light-based data transmitter |
| TSOP IR Receiver | Light-based data receiver |
| 16x2 LCD + I2C converter | Displays received distance (Rx side) |
| 12V battery packs ×2 | Power for each Arduino |

## Repository structure

```
├── transmitter/
│   └── transmitter.ino   # Reads ultrasonic sensor, sends distance via IR LED
├── receiver/
│   └── receiver.ino      # Decodes IR signal, displays distance on LCD
└── docs/
    └── images/           # Block diagram, circuit diagrams, test results
```

## Diagrams

**Block diagram**

![Block diagram](docs/images/block_diagram.jpg)

**Transmitter circuit** (ultrasonic sensor + Arduino + IR LED)

![Transmitter circuit](docs/images/transmitter_circuit.jpg)

**Receiver circuit** (IR receiver + Arduino + I2C LCD)

![Receiver circuit](docs/images/receiver_circuit.jpg)

**Working model**

![Working model](docs/images/working_model.jpg)

**Distance readout on LCD (test results)**

![LCD results](docs/images/lcd_results.jpg)

## Software

- **Arduino IDE**
- Libraries: `IRremote`, `Wire`, `LiquidCrystal_I2C`
- Transmitter: Trigger pin = 5, Echo pin = 6, IR LED pin = 3
- Receiver: IR receive pin = 11, LCD I2C address = `0x27`

## Results

- **Functional:** transmitter reliably reads distance and sends it through
  the IR LED; receiver decodes it correctly and displays it on the LCD.
- **Speed:** no noticeable delay between object detection and display —
  the IR LED toggling is fast enough for real-time readout.
- **Accuracy:** IR wavelength range (780 nm – 1 mm) transmitted cleanly
  between LED and TSOP receiver.
- **Test conditions:**
  - Clear water: data transferred flawlessly.
  - Muddy water (sand, stones, mud, silt): data still transferred
    correctly, with only negligible errors.

## Applications

Marine research (real-time oceanographic sensor data), ROV/UUV
communication, environmental monitoring (coral health, pollution tracking),
underwater archaeology, aquaculture monitoring, and defense (stealthy,
low-interception line-of-sight links).

## Limitations

- Signal range is limited — light attenuates quickly in water, more so in
  turbid/murky conditions.
- Requires a clear line of sight between transmitter and receiver.
- Powering strong-enough light sources underwater is energy-intensive for
  battery-powered devices.
- Components need waterproofing/pressure-resistance for real deployment,
  which this prototype does not implement.
- No standardization yet for underwater LiFi protocols (unlike established
  acoustic communication methods).

## References

1. Deepak Kumar et al., "Li-Fi Technology: Data Transmission through Visible Light," *IJSER*, Vol. 6, Issue 2, Feb 2021.
2. Rozin Badeel et al., "A review on Lifi network research: Open issues, Applications and future directions," Special Issue — Millimeter-Wave and Terahertz Technologies, Vol. 11, Issue 23, Nov 2021.
3. Omar Faruq et al., "Lifi technology based long range free space communication data transmit evaluation system," *IJSER*, Vol. 14, Issue 3, Apr 2023.
4. Deepa Ramesh Kumar et al., "Arduino based visible light communication between two Devices Using LiFi Technology," *ICAECA*, 2021.
5. N. Lorriere et al., "Photovoltaic Solar Cells for Outdoor LiFi Communications," *Journal of Lightwave Technology*, 2021.

## Team

- Afnan Khan (4JN22EC003)
- Mohammed Aahil (4JN22EC049)
- Mansur Khan (4JN23EC401)
- Subhan S (4JN23EC408)

Guide: Dr. Shwetha H R, Assistant Professor, Dept. of ECE, JNNCE Shimoga.

## License

Academic project — shared for portfolio purposes. Feel free to reference or
learn from it; please cite the original team if reusing substantial parts.
