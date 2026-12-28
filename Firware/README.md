# ESP32 PlatformIO project

Open this folder in PlatformIO to build the safe. Run `pio run -e esp32dev` here and use 9600 baud for the serial console. PlatformIO resolves the dependencies in `platformio.ini`; the bundled Adafruit folders contain library sources and standalone examples.

## Contents

- [.gitignore](./.gitignore) — Lists files Git should ignore.
- [libraries.txt](./libraries.txt) — Lists the RFID library for Wokwi.
- [platformio.ini](./platformio.ini) — Selects the ESP32 board, Arduino framework, serial speed and libraries.
- [wokwi-project.txt](./wokwi-project.txt) — Points to the online simulation.
- [.vscode/](./.vscode/README.md) — VS Code uses these local settings for code completion and debugging.
- [Adafruit BusIO/](./Adafruit%20BusIO/README.md) — BusIO abstracts I2C, SPI and custom device communication so drivers can read and write registers.
- [Adafruit GFX Library/](./Adafruit%20GFX%20Library/README.md) — GFX provides text, shape and bitmap drawing primitives for display drivers such as SSD1306.
- [Adafruit SSD1306/](./Adafruit%20SSD1306/README.md) — This driver buffers graphics in memory and transfers them to an SSD1306 OLED over I2C or SPI.
- [src/](./src/README.md) — PlatformIO compiles the safe application here.
- [test/](./test/README.md) — Bench tests for enrollment, timing and recovery, plus a separate LED and OLED demo.
