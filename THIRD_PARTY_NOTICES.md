# Third-Party Dependencies and Licenses

This file summarizes the third-party libraries declared by CalcOS, the bundled TFT_eSPI driver, and the ESP32 platform/framework used by the current build. Keep each component's original license and copyright notices when redistributing source code or firmware.

Versions below are those currently resolved in the local PlatformIO environment. `platformio.ini` uses version ranges for the registry libraries; XPT2046_Touchscreen is pinned to a full Git commit. This summary should be reviewed when dependencies are updated.

## Libraries declared in `platformio.ini`

| Dependency | Resolved version | Use in CalcOS | License | Source / notices |
| --- | --- | --- | --- | --- |
| Adafruit GFX Library | 1.12.6 | Used by the display libraries | BSD 3-Clause | [Upstream](https://github.com/adafruit/Adafruit-GFX-Library); license file is supplied by PlatformIO with the library. |
| Adafruit SSD1306 | 2.5.16 | Used for the diagnostic OLED | BSD 3-Clause | [Upstream](https://github.com/adafruit/Adafruit_SSD1306); license file is supplied by PlatformIO with the library. |
| Adafruit MCP23017 Arduino Library | 2.3.2 | Used for the keypad I/O expander | BSD 3-Clause | [Upstream](https://github.com/adafruit/Adafruit-MCP23017-Arduino-Library); license file is supplied by PlatformIO with the library. |
| Adafruit BusIO | 1.17.4 | Used as a dependency by Adafruit libraries | MIT | [Upstream](https://github.com/adafruit/Adafruit_BusIO); license file is supplied by PlatformIO with the library. |
| Adafruit NeoPixel | 1.15.5 | Declared, but no include or use was found in `src/` | GNU LGPL v3, with Adafruit's additional permissions | [Upstream](https://github.com/adafruit/Adafruit_NeoPixel); `COPYING` is supplied by PlatformIO with the library. Consider removing this declaration if it is not needed. |
| ArduinoJson | 7.4.3 | Used by the AI client | MIT | [Upstream](https://github.com/bblanchon/ArduinoJson); license file is supplied by PlatformIO with the library. |
| XPT2046_Touchscreen | 1.4.0 (`f956c5d8ce3bf39169c7378416b89e7cfe70a034`) | Used by touchscreen input | MIT-style license with an additional development-funding notice condition | [Upstream](https://github.com/PaulStoffregen/XPT2046_Touchscreen); copyright and permission notice are included in its source files. |

## Bundled driver

| Dependency | Version | License | Source / notices |
| --- | --- | --- | --- |
| TFT_eSPI (`drivers/TFT_eSPI/`) | 2.5.43 | FreeBSD-style license; the distribution also contains code and fonts with separate MIT and BSD notices | [Upstream](https://github.com/Bodmer/TFT_eSPI); see `drivers/TFT_eSPI/license.txt` and `drivers/TFT_eSPI/Fonts/GFXFF/license.txt`. |

The bundled driver and its contents are not relicensed under CalcOS's MIT license. Their included notices continue to apply.

## Bundled fonts and visual marks

- `drivers/TFT_eSPI/Tools/Create_Smooth_Font/Create_font/data/Final-Frontier.ttf`: Final Frontier by Allen R. Walden. The font's copyright notice reads: “Another friendly font from Allen R. Walden. UNPROTECTED - Please distribute freely.” The font also contains the trademark notice “Software Friends, Inc. © 1993.” Preserve the font's embedded notices when redistributing it. [Font details and notice](https://www.fontspace.com/final-frontier-font-f747).
- `drivers/TFT_eSPI/Fonts/GFXFF/`: the font license file identifies Adafruit_GFX and Button-derived fonts and includes the applicable Adafruit and Bodmer notices. Keep `drivers/TFT_eSPI/Fonts/GFXFF/license.txt` with these files.
- `imgs/BluetoothLowEnergy.png` and the `BluetoothLowEnergy` bitmap in `src/Display/bitmap/bitmapimgs.h` use the Bluetooth figure mark. Bluetooth SIG owns the Bluetooth word mark and logos. The required trademark attribution is: “The Bluetooth® word mark and logos are registered trademarks owned by Bluetooth SIG, Inc.” See the [Bluetooth brand guidance](https://www.bluetooth.com/develop-with-bluetooth/marketing-branding/). Trademark use is subject to Bluetooth SIG's licensing and product qualification rules; attribution alone does not grant permission to use the mark.

All project photos, demonstration screenshots, and diagrams displayed in `README.md` were created by the project author. These original project materials, including the files in `Diagrams/`, `demonstration/`, `Pic1.jpeg`, and `Pic2.jpeg`, are covered by the repository's MIT License in `LICENSE`. The Bluetooth figure mark remains subject to the Bluetooth trademark guidance described above.

## ESP32 platform and framework

The successful local build resolved these components:

| Component | Resolved version | License / notices |
| --- | --- | --- |
| PlatformIO `espressif32` platform | 6.13.0 | Apache-2.0; [upstream](https://github.com/platformio/platform-espressif32). |
| Arduino-ESP32 framework | 3.20017.241212 (Arduino core 2.0.17) | LGPL-2.1 for the framework core; [upstream license](https://github.com/espressif/arduino-esp32/blob/master/LICENSE.md). The bundled BLE component has an Apache-2.0 license in its own directory; [BLE license](https://github.com/espressif/arduino-esp32/blob/master/libraries/BLE/LICENSE). |

The framework also supplies `HTTPClient`, `WiFi`, `BLE`, `SPI`, `Wire`, `FS`, and `LittleFS`; these are not separate `lib_deps` entries. Compiler, linker, and flashing utilities are development tools fetched by PlatformIO rather than CalcOS source dependencies; their package-specific notices apply to those tools. The platform and framework are not vendored in this repository.

The dependency scan found no external include used by `src/` that is missing from either `lib_deps`, the bundled `drivers/TFT_eSPI`, or the Arduino-ESP32 framework. `Adafruit NeoPixel` is the only declared library with no source include/use found.
