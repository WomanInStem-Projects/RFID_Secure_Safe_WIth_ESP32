# RFID Secure Safe with ESP32

An embedded access-control proof of concept exploring RFID card recognition, peripheral integration and basic access-control logic on the ESP32.

**Status:** The firmware uses a state machine for card reading, enrollment and feedback. This is an unfinished educational prototype, not a production-ready safe or a completed physical locking system.

![RFID prototype wiring reference](Hardware/rfidwithbuzzer.png)

## Implemented in the firmware

- MFRC522 RFID reader over SPI.
- SSD1306 OLED status display over I2C.
- Red and green LEDs and buzzer feedback for access decisions.
- First-start administrator password setup through the serial console.
- In-memory UID access list and password-gated registration of new cards.

The access list and administrator password are held in memory, so they are not preserved after a reset. Access decisions provide visual and audible feedback; no physical lock is actuated. The current project does not implement persistent event logging.

## How the firmware works

[main.cpp](Firware/src/main.cpp) coordinates ten states. The Arduino loop checks for input and elapsed time instead of waiting for a card, a complete line or an LED blink. Hardware transfers still take time.

| State | What happens next |
| --- | --- |
| `Setup` | Set an administrator password after reset. There is no setup timeout. |
| `Scan` | Read one card. A known UID goes to `Granted`; an unknown UID goes to `Denied`. |
| `Granted` / `Denied` | Green feedback returns to scanning. Red feedback leads to `Enroll`. |
| `Enroll` | Answer **y** to verify the password or **n** to cancel. |
| `Verify` | A match attempts to add the pending card. A mismatch goes to `Wrong`. |
| `Wrong` / `Retry` | After red feedback, **y** retries verification and **n** cancels. |
| `Notice` | Clear the pending card and show the result for 1.5 seconds before scanning again. |
| `Fault` | If the reader fails its startup check, check wiring and reset the board. |

Use LF or CRLF at 9600 baud. Wait for each prompt: the firmware discards queued input when changing states. Use a 6–64 byte password; surrounding whitespace is trimmed. Each enrollment question, password attempt and retry prompt times out after 10 seconds. A timeout or invalid yes/no answer cancels enrollment. There is no retry limit. **Retap a newly added card** to check access.

### Module guide

- [config.h](Firware/src/config.h) sets GPIO assignments, timeouts, line length and the ten-card limit.
- [Reader.cpp](Firware/src/Reader.cpp) initializes SPI and the MFRC522, then polls for cards only in `Scan`.
- [Access.cpp](Firware/src/Access.cpp) compares UID lengths and bytes and rejects duplicate or excess entries.
- [Interface.cpp](Firware/src/Interface.cpp) handles serial input, OLED messages, LEDs and buzzer timing. Serial output remains available if OLED initialization fails.

See the [source guide](Firware/src/README.md) for headers and implementation files.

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

The firmware uses a 9600-baud serial console. The upload port is detected automatically; select the correct port locally if needed. For hardware validation, follow the [bench checks](Firware/test/README.md).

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
- Custom PCB and hardware integration.
- Additional validation and security hardening.

This repository documents the firmware prototype and its limitations as they stand; planned features are not presented as implemented.
