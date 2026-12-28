# Study

These study notes follow the RFID safe project from basic electricity to printed circuit board (PCB) design. The notes, lessons and practice sketches are separate from the PlatformIO build.

## Weekly study notes

- [Week 1 — Electricity and magnetism](./Week1.png) — Explains how batteries move charge, how current creates a magnetic field and how an electromagnet can operate a relay. Sketches compare alternating current (AC) with direct current (DC).
- [Week 1, part 2 — Building and measuring circuits](./Week1.2.png) — Uses Ohm’s law to work out how much resistance an LED needs. Includes breadboard examples, tips for measuring voltage and current, and notes on switches, diodes, capacitors and transistors.
- [Weeks 2–3 — How the parts communicate](./Week2-3.pdf) — Follows the three connections in the safe: the ESP32 talks to the OLED over I2C and to the RFID reader over SPI. A coil diagram shows how the reader’s magnetic field powers a nearby passive tag without wires.
- [Week 4 onward — PCB design](./Week4+.png) — Explains how to list the parts a board needs and choose their physical sizes. An annotated board shows where components are soldered, how copper paths connect them and how connections pass between layers.

## Hardware datasheets

- [ESP32 datasheet](./esp32_datasheet_en.pdf) — Look up what each pin can do and check voltage and current limits before wiring the board.
- [MFRC522 datasheet](./MFRC522_datasheet.pdf) — Look up the RFID reader’s wiring, electrical limits and commands. The register descriptions explain which settings control the reader and where it reports its status.

## Lessons and practice sketches

- [index.html](./index.html) — Loads React, Babel and the browser lesson.
- [Info.md](./Info.md) — Explains the purpose of the practice folder.
- [Introduction.browser.jsx](./Introduction.browser.jsx) — Browser-ready version of the learning roadmap.
- [Introduction.jsx](./Introduction.jsx) — React learning roadmap for building an RFID system.
- [lcd_keypad.cpp](./lcd_keypad.cpp) — Practice sketch for displaying keypad input on an LCD.
- [logic.cpp](./logic.cpp) — Practice version of the password-only loop; initializes the reader but does not scan cards.
