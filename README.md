# RFID Secure Safe with ESP32

An embedded access-control proof of concept exploring RFID card recognition, peripheral integration and basic access-control logic on the ESP32.

**Status:** Development paused in March 2026. The firmware contains the core card-reading and enrollment flows. This is an unfinished educational prototype, not a production-ready safe or a completed physical locking system.

![RFID prototype wiring reference](Hardware/rfidwithbuzzer.png)

## Implemented in the firmware

- MFRC522 RFID reader over SPI.
- SSD1306 OLED status display over I2C.
- Red and green LEDs and buzzer feedback for access decisions.
- First-start administrator password setup through the serial console.
- In-memory UID access list and password-gated registration of new cards.

The access list and administrator password are held in memory, so they are not preserved after a reset. Access decisions provide visual and audible feedback; no physical lock is actuated. The current project does not implement persistent event logging.

## Hardware and firmware

| Component | Role |
| --- | --- |
| ESP32 DevKit V1 | Microcontroller |
| MFRC522 | RFID reader (SPI) |
| SSD1306 128x64 OLED | Status display (I2C) |
| Red / green LEDs | Denied / granted feedback |
| Passive buzzer | Audible feedback |

The firmware is written in C++ using PlatformIO and the Arduino framework. Main source: [Firware/src/main.cpp](Firware/src/main.cpp). The original folder name is retained to avoid breaking existing paths.

### Pin mapping

| Signal | ESP32 GPIO |
| --- | --- |
| OLED SDA / SCL | 13 / 14 |
| RFID SCK / MISO / MOSI | 18 / 19 / 23 |
| RFID SS / RST | 5 / 4 |
| Red / green LED | 26 / 21 |
| Buzzer | 15 |

## Getting started

Install PlatformIO Core or the PlatformIO IDE extension. From the repository root:

```sh
cd Firware
pio run
pio run -t upload
pio device monitor
```

The firmware uses a 9600-baud serial console. The upload port is detected automatically; select the correct port locally if needed. A fresh compilation and hardware test have not been performed as part of this documentation cleanup.

[Wokwi simulation](https://wokwi.com/projects/458415152295436289) provides an illustrative model; it may not reproduce the exact firmware behavior.

## Repository layout

- [Firware/](Firware/) - ESP32 project, configuration, firmware and library sources.
- [Hardware/](Hardware/) - schematic and wiring references.
- [Study/](Study/) - exploratory examples, notes and datasheets.
- [Vulnerability_research/](Vulnerability_research/) - exploratory security-analysis notes.

## Planned but not completed

- Physical keypad or other input replacing serial prompts.
- Mechanical locking actuator and enclosure.
- Persistent enrollment storage and access-event logging.
- Nonblocking state-machine design and concurrent peripheral handling.
- Custom PCB and hardware integration.
- Additional validation and security hardening.

This repository documents the firmware prototype and its limitations as they stand; planned features are not presented as implemented.
