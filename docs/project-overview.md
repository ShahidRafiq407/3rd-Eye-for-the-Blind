# Third Eye Assistive Glove

A wearable prototype that measures the distance to nearby obstacles and plays an audio cue when something is close.

![Breadboard and perfboard electronics mounted on the assistive glove](../assets/project.webp)

**Stage** · Wearable prototype

## System overview

```mermaid
flowchart TD
    n0["Ultrasonic distance sensor"] --> n1["Arduino distance and state checks"]
    n1["Arduino distance and state checks"] --> n2["DFPlayer audio cue"]
    n2["DFPlayer audio cue"] --> n3["Wearable speaker"]
```

## Project notes

- An Arduino Nano reads the ultrasonic sensor and triggers prerecorded alerts through a DFPlayer Mini and speaker.
- The firmware uses separate trigger and reset distances, so the audio does not repeatedly restart when an object sits near the threshold.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| Arduino Nano | Reads the distance sensor and handles alert state | Arduino Nano V3 in the project README. |
| HC-SR04 ultrasonic module | Measures the distance to an obstacle | Separate trigger and echo signals. |
| DFPlayer Mini | Plays a prerecorded warning | SoftwareSerial connection and microSD audio storage. |
| Speaker | Outputs the audio alert | 4 Ω or 8 Ω appears in the documented parts list. |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| Arduino Nano | Ultrasonic trigger | D2 | Arduino output to the ultrasonic sensor trigger. |
| Arduino Nano | Ultrasonic echo | D3 | Arduino input from the sensor echo. |
| Arduino Nano | SoftwareSerial receive | D10 | Arduino RX receives from DFPlayer TX. |
| Arduino Nano | SoftwareSerial transmit | D11 | Arduino TX sends to DFPlayer RX. |

## Setup and verification

1. Use the Arduino Nano sketch and install the DFRobotDFPlayerMini library. Prepare a microSD card with the alert audio expected by the sketch.
2. Check the distance reading on a bench before enabling the audio module. Confirm a close object triggers the alert and moving it away clears the alert state.
3. Check that an object close to the threshold does not cause rapid retriggering. Test with a stationary target before trying the wearable prototype.

## Configuration notes

- Pin reference: 3rd_eye_for_blind.ino, SHA-256 prefix 9f2afbbc1387. The hardware documentation identifies an Arduino Nano, HC-SR04, and DFPlayer Mini.
- The table follows the Nano perspective for serial transmit and receive. Power and speaker connections are outside this firmware-derived table.

## Source files

- [source/firmware/3rd_eye_for_blind/3rd_eye_for_blind.ino](../source/firmware/3rd_eye_for_blind/3rd_eye_for_blind.ino)

## Release notes

- The control sketch documents separate distance thresholds for activating and clearing an alert.

## Project images

![Original bench photo of the assistive glove electronics and speaker.](../assets/docs/glove-prototype.webp)
*Original bench photo of the assistive glove electronics and speaker.*

![Still from the original glove demonstration showing the wearable prototype on a hand.](../assets/docs/wearable-demo-frame.webp)
*Still from the original glove demonstration showing the wearable prototype on a hand.*
