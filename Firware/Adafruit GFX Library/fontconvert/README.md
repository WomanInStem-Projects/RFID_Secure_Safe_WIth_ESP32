# fontconvert

These host tools turn font files into C headers for GFX. They do not run on the ESP32.

## Contents

- [bdf2adafruit.py](./bdf2adafruit.py) — Converts BDF bitmap fonts to graphics headers.
- [fontconvert.c](./fontconvert.c) — Converts fonts into Adafruit glyph data.
- [fontconvert_win.md](./fontconvert_win.md) — Explains how to use the converter on Windows.
- [Makefile](./Makefile) — Builds the font converter.
- [makefonts.sh](./makefonts.sh) — Generates multiple font headers in a batch.
