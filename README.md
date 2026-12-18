# 3rd Eye for the Blind

This project is an assistive device designed to help visually impaired individuals navigate their surroundings safely. It uses an ultrasonic sensor to detect obstacles in the user's path and provides auditory feedback (voice alerts) via a DFPlayer Mini and a speaker when an obstacle gets too close.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete 3rd Eye for the Blind guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/third-eye-assistive-glove/).

## Features
- **Obstacle Detection:** Detects obstacles within 40 cm and plays an alert sound.
- **Hysteresis:** Resets the alert state only when the obstacle moves further than 50 cm, preventing rapid, annoying repetitive alerts.
- **Non-blocking Code:** The code is optimized using `millis()` instead of `delay()` to prevent the system from freezing and to ensure continuous monitoring.
- **Reliable Sensor Readings:** Includes a timeout for the `pulseIn()` function so the Arduino doesn't hang if no obstacle is present.

## Components Required
- Arduino Nano V3
- HC-SR04 Ultrasonic Sensor
- DFPlayer Mini MP3 Player Module
- Speaker (4Ω or 8Ω)
- Micro SD Card (Formatted to FAT32)
- 2x 18650 Batteries
- 18650 Battery Holder (for 2 cells)
- LM2596 Buck Converter (Step-down module)
- 2x 1kΩ Resistors
- Veroboard (Perfboard) & Connecting Wires

## Wiring Diagram

Below is the schematic flowchart of the connections:

```mermaid
flowchart LR
    BAT["18650 Battery x2<br/>(Holder)"]
    BUCK["LM2596 Buck<br/>Converter<br/>OUT = 5.0V"]
    NANO["Arduino Nano V3"]
    HC["HC-SR04<br/>Ultrasonic"]
    DF["DFPlayer Mini"]
    SPK["Speaker"]
    R1(("1kΩ"))
    R2(("1kΩ"))

    %% Power
    BAT -->|"+ → VIN+"| BUCK
    BAT -->|"- → VIN-"| BUCK
    BUCK -->|"VOUT+ → 5V"| NANO
    BUCK -->|"VOUT- → GND"| NANO

    %% HC-SR04
    NANO -->|"5V → VCC"| HC
    NANO -->|"GND → GND"| HC
    NANO -->|"D2 → TRIG"| HC
    NANO -->|"D3 ← ECHO"| HC

    %% DFPlayer
    NANO -->|"5V → VCC (pin1)"| DF
    NANO -->|"GND → GND (pin7)"| DF
    NANO -->|"D11 → RX (pin2)"| R1
    R1 --> DF
    DF -->|"TX (pin3) → D10"| R2
    R2 --> NANO

    %% Speaker
    DF -->|"SPK1 (pin6)"| SPK
    DF -->|"SPK2 (pin8)"| SPK

    linkStyle 0 stroke:#e60000,stroke-width:3px
    linkStyle 1 stroke:#000000,stroke-width:3px
    linkStyle 2 stroke:#e60000,stroke-width:3px
    linkStyle 3 stroke:#000000,stroke-width:3px
    linkStyle 4 stroke:#e60000,stroke-width:3px
    linkStyle 5 stroke:#000000,stroke-width:3px
    linkStyle 6 stroke:#f0c000,stroke-width:3px
    linkStyle 7 stroke:#00a000,stroke-width:3px
    linkStyle 8 stroke:#e60000,stroke-width:3px
    linkStyle 9 stroke:#000000,stroke-width:3px
    linkStyle 10 stroke:#ff8c00,stroke-width:3px
    linkStyle 11 stroke:#ff8c00,stroke-width:3px
    linkStyle 12 stroke:#0066ff,stroke-width:3px
    linkStyle 13 stroke:#0066ff,stroke-width:3px
    linkStyle 14 stroke:#8000ff,stroke-width:3px
    linkStyle 15 stroke:#8000ff,stroke-width:3px
```

### Important Wiring Notes:
1. **Power Supply:** The two 18650 batteries in series provide around 7.4V to 8.4V. The **LM2596 Buck Converter** is strictly required to step this voltage down to exactly **5.0V** before feeding it to the Arduino Nano and other modules. Do not power the system directly from the batteries without stepping down the voltage, as it might damage the components.
2. **DFPlayer Serial Communication:** Use 1kΩ resistors between the Arduino Nano's RX/TX pins (D10, D11) and the DFPlayer's TX/RX pins. This prevents noise and protects the DFPlayer's logic level.

## SD Card Setup
1. Format your Micro SD card to **FAT32**.
2. Add your MP3 audio alert file. Rename the file to `0001.mp3`.
3. Insert the SD card into the DFPlayer Mini.

## Installation & Upload
1. Install the required libraries in your Arduino IDE:
   - `SoftwareSerial` (built-in)
   - `DFRobotDFPlayerMini` (Search for it in Library Manager)
2. Open `3rd_eye_for_blind.ino` in the Arduino IDE.
3. Select "Arduino Nano" as the board and choose the correct COM port.
4. Click Upload.

## How it Works
1. The ultrasonic sensor constantly measures the distance of objects in front of the user every 100 milliseconds.
2. If an object is detected at a distance of **40 cm or less**, the system triggers the DFPlayer to play the audio file `0001.mp3` (e.g., "Obstacle ahead").
3. The system remembers that it is in an "alerting" state and will not repeatedly restart the audio track.
4. Once the path is clear and the nearest object is beyond **50 cm**, the state resets, allowing the alert to play again if a new obstacle is encountered.

## License
Feel free to use and modify this project for educational and open-source purposes.

[Project overview, pin assignments and setup notes](docs/project-overview.md)

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
