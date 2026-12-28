# Adafruit Bus IO Library [![Build Status](https://github.com/adafruit/Adafruit_BusIO/workflows/Arduino%20Library%20CI/badge.svg)](https://github.com/adafruit/Adafruit_BusIO/actions)


This is a helper library to abstract away I2C, SPI, and 'generic transport' (e.g. UART) transactions and registers

Adafruit invests time and resources providing this open source code, please support Adafruit and open-source hardware by purchasing products from Adafruit!

MIT license, all text above must be included in any redistribution


## Local file guide

BusIO abstracts I2C, SPI and custom device communication so drivers can read and write registers.

- [.clang-format](./.clang-format) — Defines C++ formatting rules.
- [.piopm](./.piopm) — Records PlatformIO package information.
- [Adafruit_BusIO_Register.cpp](./Adafruit_BusIO_Register.cpp) — Implements reading and changing device registers.
- [Adafruit_BusIO_Register.h](./Adafruit_BusIO_Register.h) — Declares functions for reading and changing device registers.
- [Adafruit_GenericDevice.cpp](./Adafruit_GenericDevice.cpp) — Implements custom communication methods.
- [Adafruit_GenericDevice.h](./Adafruit_GenericDevice.h) — Declares functions for custom communication methods.
- [Adafruit_I2CDevice.cpp](./Adafruit_I2CDevice.cpp) — Implements I2C communication.
- [Adafruit_I2CDevice.h](./Adafruit_I2CDevice.h) — Declares functions for I2C communication.
- [Adafruit_I2CRegister.h](./Adafruit_I2CRegister.h) — Keeps older I2C register code compatible with BusIO.
- [Adafruit_SPIDevice.cpp](./Adafruit_SPIDevice.cpp) — Implements SPI communication.
- [Adafruit_SPIDevice.h](./Adafruit_SPIDevice.h) — Declares functions for SPI communication.
- [CMakeLists.txt](./CMakeLists.txt) — Defines library build instructions for CMake.
- [component.mk](./component.mk) — Registers the library with the older ESP-IDF build system.
- [library.properties](./library.properties) — Lists Arduino library name, version and dependencies.
- [LICENSE](./LICENSE) — States the terms for using and distributing this library.
- [.github/](./.github/README.md) — Upstream contribution templates.
- [examples/](./examples/README.md) — Standalone Arduino sketches for this library.
