# CalcOS - "Project Archimedes"

###**Project incomplete; some functions contain bugs or are unfinished.!!**###

CalcOS is experimental scientific calculator firmware for an ESP32 DevKit. It combines a physical 6×6 keypad, a 320×240 TFT display, arithmetic and trigonometric expression evaluation, Wi-Fi scanning, a basic Bluetooth Low Energy service, and diagnostic display output.

The project is still under development. This guide describes the calculator, hardware, input, display, connectivity, and build flow implemented in this repository.

**I made this calculator as a high school graduation project. I designed it and wrote most of the code myself, with AI mainly helping me optimize code, provide support, and debug.**

<img src="Pic1.jpeg" alt="CalcOS_Preview1" width="500">
<img src="Pic2.jpeg" alt="CalcOS_Preview2" width="500">

## Contents

- [Project layout](#project-layout)
- [Hardware configuration](#hardware-configuration)
- [Hardware assembly](#hardware-assembly)
- [Build and upload](#build-and-upload)
- [Boot sequence](#boot-sequence)
- [Keypad and controls](#keypad-and-controls)
- [Entering and evaluating expressions](#entering-and-evaluating-expressions)
- [Expression syntax](#expression-syntax)
- [Menus and connectivity](#menus-and-connectivity)
- [Display, touch, and diagnostics](#display-touch-and-diagnostics)
- [Current limitations](#current-limitations)

## Project layout

| Path | Responsibility |
| --- | --- |
| `src/CalcOS.cpp` | Arduino `setup()` and `loop()`, startup, periodic input polling, and serial commands. |
| `src/ALUOperations/calculator.cpp` | Expression parser, expression state, evaluation, and result formatting. |
| `src/ALUOperations/operations.cpp` | Arithmetic, powers, roots, trigonometric functions, logarithms, and related numeric helpers. |
| `src/ALUOperations/math_constants.cpp` | Definitions of constants such as π and e. |
| `src/Input/buttons.cpp` | MCP23017 keypad initialization, matrix scanning, and physical key maps. |
| `src/Input/controller.cpp` | Routes keypad actions according to the currently active screen. |
| `src/Display/display.cpp` | TFT and debug OLED setup, screen drawing, calculator rendering, and text input rendering. |
| `src/Display/touch.cpp` | Touchscreen sampling and experimental touch-driven 3D view controls. |
| `src/HUD/menu_section.cpp` | Stores and reports the currently active screen or menu state. |
| `src/HUD/menu_settings.cpp` | Menu screens and Wi-Fi selection/connection flow. |
| `src/Connectivity/wifi.cpp` | Wi-Fi scanning, connection attempts, and disconnect handling. |
| `src/Connectivity/ble.cpp` | Basic BLE server and advertising setup. |
| `src/RAM/temp_memory.cpp` | Runtime state such as the current input, connection flag, operation history, and latest answer. |
| `drivers/TFT_eSPI/User_Setup.h` | TFT driver and pin configuration stored with the display library copy. |
| `platformio.ini` | PlatformIO board, framework, filesystem, and library dependency settings. |

## Hardware configuration

The project is configured for an ESP32 DevKit with an ILI9341 TFT. The display is rotated into landscape mode, so the firmware uses a 320×240 coordinate space.

### Required and optional hardware

Required for the calculator build:

- ESP32 DevKit board (`esp32dev` in PlatformIO). Its built-in Wi-Fi and Bluetooth Low Energy radios provide the wireless features; no separate radio module is needed.
- ILI9341 TFT display with a 320×240 landscape layout.
- 6×6 push-button keypad matrix.
- MCP23017 I/O expander connected at I²C address `0x27` to scan the keypad. The firmware stops during startup if it cannot find this expander.

Optional hardware for the diagnostic display and experimental touch demo:

- 128×64 SSD1306 I²C OLED diagnostic display.
- XPT2046 resistive touchscreen controller and panel.

A USB data cable is needed to upload firmware. Use a breadboard and jumper wires to assemble the circuit if it is not soldered.

Connect the ESP32 and modules to a common ground, and supply each module according to its board specifications. The firmware does not define a GPIO pin for TFT backlight control.

### Main display

The TFT setup in `drivers/TFT_eSPI/User_Setup.h` specifies:

| TFT signal | ESP32 GPIO |
| --- | ---: |
| MOSI | 23 |
| MISO | 19 |
| SCLK | 5 |
| CS | 22 |
| D/C | 2 |
| RESET | 15 |

The configured TFT SPI clock is 27 MHz. Check that the TFT_eSPI setup selected by PlatformIO matches these settings and your display module.

### Keypad expander

The 6×6 keypad is scanned through an Adafruit MCP23017-compatible I/O expander at I²C address `0x27`. The firmware creates a second I²C bus using SDA GPIO 26 and SCL GPIO 27 at 100 kHz. Expander pins 0–5 are used as pulled-up row inputs; pins 8–13 are driven as keypad columns.

If the expander does not respond at address `0x27`, startup prints an error and stops in `initbuttons()`.

### Other display and touch connections

| Component | Configuration in the firmware |
| --- | --- |
| Debug OLED | 128×64 SSD1306, I²C address `0x3C`, SDA GPIO 33, SCL GPIO 25. |
| Touch controller | XPT2046; CS GPIO 4, IRQ GPIO 34, MOSI GPIO 13, MISO GPIO 12, clock GPIO 14. |

The touch controller uses the ESP32 HSPI bus. Touch coordinates are mapped from an approximate raw range of 200–3800 into the 320×240 display area.

The wiring diagrams below show the component placement and example breadboard wiring. The GPIO assignments above are the values configured in the firmware; check module labels and pin order before wiring.

## Hardware assembly

![Complete HW](Diagrams/DiagramFinalAll.png)

![Breadboard](Diagrams/DiagramFinalBreadboard.png)

![display](Diagrams/DiagramFinalDisplay.png)

![Matrix](Diagrams/DiagramFinalMatrix.png)

## Build and upload

1. Install Visual Studio Code and the PlatformIO IDE extension, or install the PlatformIO Core command-line tools.
2. Open this project folder. PlatformIO reads the `[env:esp32dev]` environment from `platformio.ini`, resolves the declared libraries, and loads the checked-in TFT_eSPI library from `drivers/TFT_eSPI`.
3. Check the TFT_eSPI setup in `drivers/TFT_eSPI/User_Setup.h`. The build uses this repository copy, configured for the ILI9341 and the GPIO assignments listed above.
4. Build the firmware for the configured environment:

   ```sh
   pio run -e esp32dev
   ```

5. Connect the ESP32 and upload:

   ```sh
   pio run -e esp32dev -t upload
   ```

6. Open the serial monitor at 115200 baud:

   ```sh
   pio device monitor -b 115200
   ```

Depending on your operating system and the USB-to-serial bridge used by your ESP32 board, you may need to install the appropriate driver before the board appears as a serial port (such as a `COM` port on Windows). For driver and connection guidance, see Espressif's [serial connection guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/establish-serial-connection.html). If you run into upload or serial communication problems, consult Espressif's [ESP32 flashing troubleshooting guide](https://docs.espressif.com/projects/esptool/en/latest/esp32/troubleshooting.html).

The configuration selects the `esp32dev` board, the Arduino framework, a large application partition, and LittleFS as the filesystem. `lib_extra_dirs = drivers` points to a repository-relative path, so the custom TFT_eSPI setup is selected consistently without relying on libraries installed elsewhere on the developer's computer. The current `data` directory is empty, so the calculator does not need a filesystem image for its normal operation.

## Boot sequence

The Arduino `setup()` function in `src/CalcOS.cpp` runs once after reset:

1. Initialize the TFT, debug OLED, and touch controller.
2. Start the serial port at 115200 baud and print startup messages.
3. Initialize the keypad I/O expander and configure its matrix pins.
4. Print a few basic arithmetic values to the serial monitor as startup diagnostics.
5. Draw the calculator screen and update the debug OLED with hardware statistics.

After setup, `loop()` repeatedly checks the touchscreen, refreshes debug statistics, scans the keypad, and processes any supported serial commands. The keypad scanner detects a press when a key changes from released to pressed and waits for the key to be released before accepting it again.

## Keypad and controls

The standard calculator key map is arranged as follows:

| Row | Keys, left to right |
| --- | --- |
| 1 | Shift, `(`, `)`, `^`, Up, Menu |
| 2 | `sqrt`, `sqr`, `ln`, Left, Enter, Right |
| 3 | `/`, `7`, `8`, `9`, Down, `sin` |
| 4 | `*`, `4`, `5`, `6`, unused, `cos` |
| 5 | `-`, `1`, `2`, `3`, unused, `tg` |
| 6 | `+`, `0`, `.`, `pi`, `ans`, Equal |

In the calculator screen:

- Number and operation keys append tokens to the current expression.
- `sqr` is inserted as `^2`.
- Shift is a one-key modifier: press Shift, then the desired key. `Shift + pi` inserts `int(`, `Shift + ans` inserts the integration variable `x`, and `Shift + tg` inserts a comma.
- `pi` inserts the π constant and `ans` refers to the most recent successful result.
- Up deletes the last expression token. If the end of the expression is a multi-character name such as `sqrt`, `sin`, `ans`, or `pi`, the delete handler removes that whole name.
- Equal evaluates the expression. The Enter key does not evaluate calculator expressions.
- Left and Right currently have no calculator editing action.
- Menu opens or leaves the menu screen.

The full calculator Shift map is:

| Row | Shifted keys, left to right |
| --- | --- |
| 1 | Shift, `(`, `)`, `^`, Up, Menu |
| 2 | `sqrt`, `sqr`, `exp`, Left, Enter, Right |
| 3 | `/`, `7`, `8`, `9`, Down, `asin` |
| 4 | `*`, `4`, `5`, `6`, `int(`, `acos` |
| 5 | `-`, `1`, `2`, `3`, unused, `,` |
| 6 | `+`, `0`, `.`, `int(`, `x`, Equal |

Shift is cleared after one key press. The `int(` shortcut is available on both the row 4 fifth key and the bottom row `pi` key; the bottom row shortcuts are used in the example above.

In a text-entry screen, the same physical keys are interpreted through a separate keyboard map. Enter appends the currently selected character, Left and Right change the selected character, Shift cycles character classes, Down appends a space, Up submits a Wi-Fi password or calculates an integral, and the key mapped as `^` deletes the last input character. BLE chat uses direct letter, number, and symbol maps; other text-entry screens use the on-screen character selector for numbers and symbols.

### Calculate a definite integral from the calculator

The integral can be entered directly on the main calculator screen; the AI menu is not required. The parser uses Simpson's rule with 128 subdivisions and evaluates trigonometric functions in degrees, like the rest of the calculator.

For example, to calculate the definite integral of x squared from 0 to 1, enter:

```text
int(x*x,0,1)
```

Key sequence:

1. Press `Shift`, then `pi` to insert `int(`.
2. Press `Shift`, then `ans` to insert `x`.
3. Press `*`, then `Shift` + `ans` to insert the second `x`.
4. Press `Shift` + `tg` to insert a comma, then enter `0`.
5. Press `Shift` + `tg` again, then enter `1`.
6. Press `)` and then `Equal`.

The result is approximately `0.333333`. `int(expression, lower, upper)` and `integral(expression, lower, upper)` are accepted by the parser. The indefinite-integral option remains in the AI menu and requires a configured AI server and Wi-Fi connection.

### Text-entry character selector

When a text-entry screen is open, the character preview at the bottom shows the selected character. Use Left and Right to move through the current set, Shift to cycle sets, and Enter to append the preview character. The sets are lowercase letters, uppercase letters, digits, and symbols, in that order. The selected index resets when a new input screen opens.

The physical 6x6 layout in ordinary text-entry screens is:

| Row | Keys, left to right |
| --- | --- |
| 1 | Shift, Left, Enter, Right, delete (`^`), Menu |
| 2 | `a`, `b`, `c`, `d`, `e`, `f` |
| 3 | `g`, `h`, `i`, `j`, `k`, `l` |
| 4 | `m`, `n`, `o`, `p`, `q`, `r` |
| 5 | `s`, `t`, `u`, `v`, `w`, `x` |
| 6 | `y`, `z`, Space, newline, Down, Up |

In ordinary text-entry screens, the letter keys insert their mapped letters directly. Use the preview selector to enter digits and symbols. In BLE chat, Shift changes the direct keyboard layout for the letter rows:

| Shift set | Rows 2-6, left to right |
| --- | --- |
| Lowercase | `a b c d e f` / `g h i j k l` / `m n o p q r` / `s t u v w x` / `y z Space newline Down Up` |
| Uppercase | `A B C D E F` / `G H I J K L` / `M N O P Q R` / `S T U V W X` / `Y Z Space newline Down Up` |
| Numbers | `1 2 3 4 5 6` / `7 8 9 0 . ,` / `+ - * / = :` / `( ) ! ? ' \"` / `Space Space Space newline Down Up` |
| Symbols | `@ # $ % & ^` / `* ( ) _ - +` / `= [ ] { } \\` / `: ; ' \" , .` / `/ ? Space newline Down Up` |

### AI expression-assembler keyboard

The AI expression assembler has a function-oriented map. Rows are shown left to right:

| Row | Keys |
| --- | --- |
| 1 | `x`, `(`, `)`, `^`, `del`, Menu |
| 2 | `sqrt`, `sqr`, `ln`, Left, Enter, Right |
| 3 | `/`, `7`, `8`, `9`, `intdef`, `sin` |
| 4 | `*`, `4`, `5`, `6`, unused, `cos` |
| 5 | `-`, `1`, `2`, `3`, unused, `tg` |
| 6 | `+`, `0`, `.`, `pi`, `e`, Equal |

`intdef` is currently a placeholder in this map; use the main calculator's `Shift + pi` shortcut for a definite integral.

## Entering and evaluating expressions

The calculator keeps the expression in `CurrentExpression` in `calculator.cpp`. Each key press is converted by `buttons.cpp` into a string token; `controller.cpp` routes the token based on the active menu state. In calculator mode, number tokens and operator tokens are passed to `MountExpression()`.

`MountExpression()` appends the token, updates the expression line on the TFT, and prints the expression to the serial monitor. If the previous calculation has completed, the first new digit or function starts a fresh expression. If the first new token is a binary operator, the expression starts with `ANS`, so a user can continue from the previous result (for example, pressing `+` starts `ANS+`).

When Equal is pressed, the code:

1. Ignores the request if the expression is empty.
2. Adds the expression to the in-memory history.
3. Redraws the history area and clears the previous result field.
4. Parses and evaluates the expression.
5. Shows the result at the right side of the expression row, or displays an error message if parsing or evaluation fails.
6. Saves a successful result as `ANS` and clears the current expression for the next calculation.

Results are formatted to at most six decimal places, with trailing zeroes and a trailing decimal point removed. The history stores up to ten expressions, newest first. Both history and the latest answer are held in RAM and are cleared when the ESP32 restarts.

When a new expression is typed after a result, the calculator redraws the whole expression/result row before printing the new expression. This prevents old result pixels from remaining beside the new input.

## Expression syntax

The parser in `calculator.cpp` uses these precedence levels, from lowest to highest:

1. Addition and subtraction: `+`, `-`
2. Multiplication and division: `*`, `/`
3. Unary signs: `+`, `-`
4. Exponentiation: `^`

Parentheses can group sub-expressions. The parser also accepts implicit multiplication before a parenthesized expression or a named value/function, such as `2(3+4)` or `2sin(30)`.

Recognized names include:

| Name | Meaning |
| --- | --- |
| `pi` | π constant. |
| `ans` | Most recent successful calculator result. |
| `e` | Euler's number. The parser recognizes it, but the standard calculator key map has no direct `e` key. |
| `sin(x)`, `cos(x)` | Sine and cosine. |
| `tg(x)`, `tan(x)` | Tangent. |
| `sqrt(x)` | Square root. |
| `ln(x)` | Natural logarithm. |
| `log(x)` | Base-10 logarithm by default. |
| `x` | Integration variable; valid inside an integral. |
| `int(expression, lower, upper)` | Numerically evaluates a definite integral using Simpson's rule. |
| `integral(expression, lower, upper)` | Alias for `int(...)`. |
| `asin(x)`, `acos(x)`, `atan(x)` | Inverse trigonometric functions, returning degrees. |
| `exp(x)` | e raised to x. |

Trigonometric functions currently use degrees. The operation helpers contain other numeric functions, but only the names listed above are connected to the expression parser. For example, a helper existing in `operations.cpp` does not necessarily mean it can be entered as a calculator expression.

Division by zero, invalid syntax, non-finite results, negative square-root input, and invalid logarithm inputs produce an error result. The parser reports errors rather than returning an infinite or NaN answer as a normal result.

## Menus and connectivity

### Menu navigation

Press Menu to open the menu from the calculator. Use Left and Right to change the selected menu card, then press Enter to open it. Press Menu to return to the calculator. The current menu code contains unfinished paths, so not every displayed option represents a complete feature.

### Wi-Fi

Opening the Wi-Fi screen starts a station-mode scan and displays up to seven discovered networks. Up and Down move the selection marker. Enter opens the password text-entry screen. Press Up in that screen to attempt the connection; the firmware waits up to 15 seconds and then shows a success or failure screen. After a failed attempt it disconnects the station before returning to the menu, so a later visit can scan again. An empty scan displays “No networks found.”

The Wi-Fi connection state and connected network name are held in runtime memory. The code does not provide a screen for storing or managing multiple saved networks.

### Bluetooth Low Energy

Opening the BLE menu initializes a BLE server named `CalcOS`, creates a service, and advertises it. Its characteristic supports read, write, and notify operations and starts with an empty value. BLE pairing, bonding, and application-level authentication are not configured. Any nearby compatible BLE client can connect without authenticating, read the characteristic, write messages, and subscribe to notifications. Do not send sensitive information over this BLE chat.

When a client connects, CalcOS records its Bluetooth address and opens the chat screen. Messages typed on CalcOS are sent as BLE notifications. Incoming writes are queued and combined into chat messages when a carriage return or newline arrives, or after 180 ms without more data. The BLE receive loop runs from the main loop. If the receive queue fills, incoming chunks can be dropped. When the client disconnects, pending receive data is cleared and advertising resumes while the BLE screen remains open. Press Menu to leave BLE chat; CalcOS disconnects the client and stops advertising.

### LM Studio AI server

The AI client uses LM Studio's native `POST /api/v1/chat` endpoint over HTTP without TLS. Requests, responses, and any API key are not encrypted in transit, so use this connection only on a trusted local network. Set `AI_ENDPOINT_URL` in `src/AI/ai_config.h` to the computer's LAN address (for example `http://192.168.1.16:1234/api/v1/chat`), and set `AI_DEFAULT_MODEL` to an exact model ID returned by `GET http://<PC-IP>:1234/v1/models`. `localhost` would point to the ESP32 itself. Start the LM Studio local server and make it reachable from the ESP32 on the same network. `AI_API_KEY` is optional and is only needed if server authentication is enabled.

## Display, touch, and diagnostics

The main TFT uses `TFT_eSPI` for text, shapes, and bitmaps. `display.cpp` centralizes screen drawing and provides helpers for fixed-position text, wrapped text, borders, and calculator history/results. The calculator history is drawn above the active expression; the expression and result share the bottom row.

The XPT2046 touch path is experimental rather than a complete touch interface. It converts raw touch coordinates to screen coordinates, prints the coordinates and pressure to Serial, and draws a point. Touch movement is also used by the 3D cube view controls; it is not routed through the keypad controller as calculator input.

The 128×64 OLED is a diagnostic display. The main loop refreshes it with the serial baud rate, CPU frequency, free heap, and estimated heap usage. Key presses, current expressions, connection status, and results are also written to the serial monitor in relevant code paths.

For basic input debugging, the serial command parser accepts one of these commands per line at 115200 baud: `up`, `down`, `left`, `right`, `menu`, or `enter`. It does not provide serial commands for entering digits or arithmetic operators.

## Current limitations

- The Math Engine menu card is a placeholder and currently opens a “to be done” screen.
- In the AI menu, the Integrals and Equations entries do not open a workflow. Several Function submenu entries, including derivative and graph actions, are also unfinished. The function-study assembler and AI free-chat paths are wired to the configured AI server; the indefinite-integral path is present in code but is not reachable through the current menu flow.
- The AI function-study assembler's `intdef` key is a placeholder. Definite integrals can instead be evaluated from the main calculator using the numerical `int(expression, lower, upper)` function.
- Trigonometric mode is fixed to degrees in the current operation implementation.
- Definite integrals are numerical approximations using 128 Simpson subdivisions; they are not symbolic antiderivatives.
- Touch input is experimental, separate from calculator keypad input, and only controls the 3D graph test view.
- BLE chat is unauthenticated; any nearby compatible BLE client can connect. See the Bluetooth Low Energy section for details.
- The firmware has no saved-network management, and Wi-Fi credentials are not persisted to flash.
- Serial input supports navigation commands only; it cannot enter digits or calculator operators.

## License

The MIT License in `LICENSE` covers the following CalcOS project content:

- `README.md`.
- The `src/` directory and its contents.
- The `Diagrams/` directory and its contents.
- All images displayed in `README.md`.

The `drivers/` directory and its contents are distributed under their own respective licenses, including the license notices included with `drivers/TFT_eSPI`. Libraries declared in `platformio.ini` also remain under their respective licenses. Keep the supplied copyright and license notices when redistributing these third-party components.

See [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) for a summary of dependencies and their licenses.

## Demonstrations

### Calculator

Calculator home screen:

![CalcOS calculator home screen](demonstration/CalculatorMain.jpeg)

### AI assistant

AI menu and function study mode:

![AI menu](demonstration/Menu_AI.jpeg)
![AI function study mode](demonstration/AiMode.jpeg)
![AI function menu](demonstration/AiMode_FunctionMenu.jpeg)
![Function study with AI](demonstration/AiMode_Function.jpeg)
![Second AI function study screen](demonstration/AIMode_Functrion2.jpeg)
![AI function study result](demonstration/Ai_FunctionStudyResult.jpeg)

Free chat with the assistant:

![Free chat with AI](demonstration/Ai_FreeChatMode.jpeg)
![AI assistant response](demonstration/Ai_FreeChatResult.jpeg)

### Connectivity

Wi-Fi menu and Bluetooth Low Energy chat screens:

![Wi-Fi menu](demonstration/Menu_WiFi.jpeg)
![Bluetooth Low Energy menu](demonstration/Menu_BLE.jpeg)
![BLE chat - screen 1](demonstration/BLE_1.jpeg)
![BLE chat - screen 2](demonstration/BLE_2.jpeg)
![BLE chat - screen 3](demonstration/BLE_3.jpeg)

### 3D visualization

![3D visualization menu](demonstration/Menu_3D.jpeg)

### Animated demo

3D Demo Test:

![Animated demonstration of CalcOS](demonstration/Sequence%2001.gif)
