# Adafruit GFX Library ![Build Status](https://github.com/adafruit/Adafruit-GFX-Library/workflows/Arduino%20Library%20CI/badge.svg)

This is the core graphics library for all our displays, providing a common set of graphics primitives (points, lines, circles, etc.). It needs to be paired with a hardware-specific library for each display device we carry (to handle the lower-level functions).

Adafruit invests time and resources providing this open source code, please support Adafruit and open-source hardware by purchasing products from Adafruit!

Written by Limor Fried/Ladyada for Adafruit Industries.
BSD license, check license.txt for more information.
All text above must be included in any redistribution.

Recent Arduino IDE releases include the Library Manager for easy installation. Otherwise, to download, click the DOWNLOAD ZIP button, uncompress and rename the uncompressed folder Adafruit_GFX. Confirm that the Adafruit_GFX folder contains Adafruit_GFX.cpp and Adafruit_GFX.h. Place the Adafruit_GFX library folder your ArduinoSketchFolder/Libraries/ folder. You may need to create the Libraries subfolder if its your first library. Restart the IDE.

**You will also need to install the latest Adafruit BusIO library.** Search for "Adafruit BusIO" in the library manager, or install by hand from https://github.com/adafruit/Adafruit_BusIO

# Useful Resources

- Image2Code: This is a handy Java GUI utility to convert a BMP file into the array code necessary to display the image with the drawBitmap function. Check out the code at ehubin's GitHub repository: https://github.com/ehubin/Adafruit-GFX-Library/tree/master/Img2Code

- drawXBitmap function: You can use the GIMP photo editor to save a .xbm file and use the array saved in the file to draw a bitmap with the drawXBitmap function. See the pull request here for more details: https://github.com/adafruit/Adafruit-GFX-Library/pull/31

- 'Fonts' folder contains bitmap fonts for use with recent (1.1 and later) Adafruit_GFX. To use a font in your Arduino sketch, \#include the corresponding .h file and pass address of GFXfont struct to setFont(). Pass NULL to revert to 'classic' fixed-space bitmap font.

- 'fontconvert' folder contains a command-line tool for converting TTF fonts to Adafruit_GFX header format.

- You can also use [this GFX Font Customiser tool](https://github.com/tchapi/Adafruit-GFX-Font-Customiser) (_web version [here](https://tchapi.github.io/Adafruit-GFX-Font-Customiser/)_) to customize or correct the output from [fontconvert](https://github.com/adafruit/Adafruit-GFX-Library/tree/master/fontconvert), and create fonts with only a subset of characters to optimize size.

---

### Roadmap

The PRIME DIRECTIVE is to maintain backward compatibility with existing Arduino sketches -- many are hosted elsewhere and don't track changes here, some are in print and can never be changed! This "little" library has grown organically over time and sometimes we paint ourselves into a design corner and just have to live with it or add progressively more ungainly workarounds.

**We are grateful for everyone's contributions, but pull requests for the following will NOT be merged:**

- Additional or incompatible font formats (see Prime Directive above). There are already two formats and the code is quite bloaty there as it is. This also creates liabilities for tools and documentation. What's there isn't perfect but it does the job.

- Additional or incompatible bitmap formats, for similar reasons. It's getting messy.

- Adding background color to custom fonts to erase prior screen contents. The ONLY acceptable methods are to clear the area with a filled rect, or (to avoid flicker) draw text into a GFXcanvas1 and copy to screen with drawBitmap() w/background color. This is on purpose and by design. We've discussed this. Glyphs can overlap.

- Scrolling, whether hardware- or software-based. Such implementations tend to rely on hardware-specific features (not universally available), read access to the screen's framebuffer (ditto) and/or the addition of virtual functions in GFX which them must be added in *every* subclass, of which there are many. The GFX API is largely "set" at this point and this is just a limitation we live with now.

- Please don't reformat code for the sake of reformatting code. The resulting large "visual diff" makes it impossible to untangle actual bug fixes from merely rearranged lines. clang-format will be the final arbiter.

- Please no more pentagram-drawing PRs. Any oddly-specific drawing functions can go in your own code and aren't helpful in a library context.

If you *must* have one of these features, consider creating a fork with the features required for your project...it's easy to keep synced with the upstream code.


## Local file guide

GFX provides text, shape and bitmap drawing primitives for display drivers such as SSD1306.

- [.clang-format](./.clang-format) — Defines C++ formatting rules.
- [.gitignore](./.gitignore) — Lists files Git should ignore.
- [.piopm](./.piopm) — Records PlatformIO package information.
- [Adafruit_GFX.cpp](./Adafruit_GFX.cpp) — Implements drawing text, shapes and images.
- [Adafruit_GFX.h](./Adafruit_GFX.h) — Declares functions for drawing text, shapes and images.
- [Adafruit_GrayOLED.cpp](./Adafruit_GrayOLED.cpp) — Implements buffered monochrome and grayscale displays.
- [Adafruit_GrayOLED.h](./Adafruit_GrayOLED.h) — Declares functions for buffered monochrome and grayscale displays.
- [Adafruit_SPITFT.cpp](./Adafruit_SPITFT.cpp) — Implements color display communication.
- [Adafruit_SPITFT.h](./Adafruit_SPITFT.h) — Declares functions for color display communication.
- [Adafruit_SPITFT_Macros.h](./Adafruit_SPITFT_Macros.h) — Defines shortcuts for fast display operations.
- [CMakeLists.txt](./CMakeLists.txt) — Defines library build instructions for CMake.
- [component.mk](./component.mk) — Registers the library with the older ESP-IDF build system.
- [gfxfont.h](./gfxfont.h) — Defines the data structure for custom fonts.
- [glcdfont.c](./glcdfont.c) — Stores the default bitmap characters.
- [library.properties](./library.properties) — Lists Arduino library name, version and dependencies.
- [license.txt](./license.txt) — States the terms for using and distributing this library.
- [.github/](./.github/README.md) — Upstream contribution templates.
- [examples/](./examples/README.md) — Standalone Arduino sketches for this library.
- [fontconvert/](./fontconvert/README.md) — These host tools turn font files into C headers for GFX.
- [Fonts/](./Fonts/README.md) — Include the header for the typeface and size you need, then pass its font object to `setFont()`.
