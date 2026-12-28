# Firmware bench tests

Use these checks after changing the access-control flow. They describe expected behavior, not recorded passes. The LED sketch is a separate demonstration; flash the safe firmware for these checks.

## Setup

From the [PlatformIO project](../README.md), run `pio run -e esp32dev` and then `pio run -e esp32dev -t upload` with the board connected. Open `pio device monitor -b 9600` and select newline termination if using another terminal. Reset the board with the monitor open.

Use two distinct, initially unregistered cards (A and B) and a disposable test password. Remove each card between taps. Check both the serial output and OLED. “Granted” means feedback from the prototype, not movement of a physical lock.

## Access and enrollment

| Action | Expected result |
| --- | --- |
| During initial setup, submit a five-character password, then a valid six-character password. | Setup rejects the short entry. Only the valid entry advances to scanning. |
| Tap A, decline enrollment, then tap A again. | Both scans deny access. Declining returns to scanning without changing the list. |
| Request enrollment for A and enter a wrong password. Cancel if prompted to retry. | No success indication or new entry. A remains unknown on the next scan. |
| Request enrollment again and supply the correct password. Remove and retap A. | Enrollment succeeds once. The new scan grants access with green feedback and no enrollment prompt. |
| Tap B, request enrollment, and present A while the password prompt is open. Cancel and rescan B. | Presenting A does not approve B or replace the pending card. B remains unknown. |
| Repeatedly scan A, then scan B. | A continues to work without duplicate enrollment. B still receives red denial feedback. |

## Timing and recovery

- Leave each enrollment prompt unanswered beyond its configured timeout. Repeat with a partial line and no newline. Confirm scanning resumes, the pending UID is discarded and completing the old line cannot enroll a card.
- Send an empty answer, then an invalid choice at the enrollment prompt. Neither should add a card. Check that the next valid choice works or the device returns to scanning.
- Watch a complete feedback cycle without typing. The buzzer must stop and LEDs return to their idle levels. Check for repeated blank serial lines or duplicate prompts while idle.
- With enough test cards, fill the configured list and attempt one more authorized enrollment. Expect a clear refusal, no reset and continued access for the first and last enrolled cards.
- Reset and compare the resulting credentials and card list with the documented storage policy. For RAM-only storage, expect password setup again and A to be unknown.

Record the firmware revision, board, action, expected result, observed result and pass/fail for each run. Omit passwords and full card identifiers from shared logs.

## Files

- [test_led.cpp](./test_led.cpp) — Manual OLED and green LED demonstration. Its pins and serial speed differ from the safe firmware; check them before wiring or flashing.
