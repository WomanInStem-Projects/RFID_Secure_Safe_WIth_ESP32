# Safe firmware

PlatformIO compiles the C++ files here. Headers expose each module to the others.

- [main.cpp](main.cpp) coordinates the state machine and verifies the administrator password in RAM.
- [config.h](config.h) defines pins, timeouts, input length and card capacity.
- [Access.h](Access.h) describes a binary card ID and the in-memory allowlist.
- [Access.cpp](Access.cpp) compares complete IDs and refuses duplicate or excess entries.
- [Reader.h](Reader.h) declares startup and single-scan operations.
- [Reader.cpp](Reader.cpp) sets up SPI, checks the MFRC522 and reads one card at a time.
- [Interface.h](Interface.h) declares screen, serial and feedback operations.
- [Interface.cpp](Interface.cpp) draws messages, collects bounded input and times the LEDs and buzzer.
- [logic.txt](logic.txt) preserves the earlier password-only sketch; it is not compiled.
- [README.md](README.md) describes these files and their behavior.

## Following a scan

Set a 6–64 byte password after each reset. Use 9600 baud and LF or CRLF; surrounding whitespace is trimmed. Wait for each prompt before typing. An unavailable reader at startup stops scanning until reset.

A known card receives green feedback and returns to scanning. An unknown card receives red feedback, then an enrollment question. Answer y and provide the administrator password. A wrong password leads to a retry question. Each question and password attempt expires after 10 seconds; initial setup has no deadline. Canceling or timing out clears the pending card. The reader is polled only in the scan state. Enrollment does not grant access; retap the card to check it.

The loop checks elapsed time rather than waiting for a blink, a card or a complete line. Hardware transfers still take time. The list holds ten cards in RAM. There is no persistent storage, retry limit or lock actuator. See the [bench checks](../test/README.md).
