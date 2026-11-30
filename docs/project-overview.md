# Third Eye Assistive Glove

A wearable prototype that measures the distance to nearby obstacles and plays an audio cue when something is close.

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
