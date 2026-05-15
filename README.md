# ESP32 Calculator with 4×4 Keypad and LCD I2C

A simple embedded calculator built using **ESP32**, a **4×4 matrix keypad**, and a **16×2 LCD with I2C module**. Developed with the Arduino framework for embedded systems learning.

![ESP32](https://img.shields.io/badge/ESP32-240MHz-blue) ![Language](https://img.shields.io/badge/language-C%2B%2B%20%2F%20Arduino-green) ![Type](https://img.shields.io/badge/type-Embedded-orange)

---

## Features

- Basic arithmetic operations: addition (`+`), subtraction (`-`), multiplication (`*`), division (`/`)
- Support for negative numbers on both operands
- Division by zero protection — displays `Error: Div/0`
- Continuous calculations after pressing `=`
- Expression shown on LCD line 1, result on line 2
- `C` key to clear and reset

---

## Hardware Components

| Component | Specs | Quantity |
|---|---|---|
| ESP32 Dev Module | 240 MHz, WiFi/BT | 1 |
| 16×2 LCD with I2C module | Address 0x27, 5V | 1 |
| 4×4 Matrix Keypad | 16 keys, row-column scan | 1 |
| USB ISP Programmer (MiniCore Programmer) | USB, in-system programming | 1 |
| Jumper Wires | Male-to-male | Several |

---

## Circuit Connections

### LCD I2C → ESP32

| LCD Pin | ESP32 Pin | Description |
|---|---|---|
| GND | GND | Common ground |
| VCC | 5V | 5V from USB |
| SDA | GPIO 21 | I2C data line |
| SCL | GPIO 22 | I2C clock line |

> **Note:** GPIO 21 and GPIO 22 are ESP32's default hardware I2C pins — more stable and faster than software I2C.

### Keypad → ESP32

| Keypad Pin | ESP32 Pin | Keypad Pin | ESP32 Pin |
|---|---|---|---|
| R1 (Row 1) | GPIO 13 | C1 (Col 1) | GPIO 26 |
| R2 (Row 2) | GPIO 12 | C2 (Col 2) | GPIO 25 |
| R3 (Row 3) | GPIO 14 | C3 (Col 3) | GPIO 33 |
| R4 (Row 4) | GPIO 27 | C4 (Col 4) | GPIO 32 |

---

## Keypad Layout

```
┌───┬───┬───┬───┐
│ 1 │ 2 │ 3 │ + │
├───┼───┼───┼───┤
│ 4 │ 5 │ 6 │ - │
├───┼───┼───┼───┤
│ 7 │ 8 │ 9 │ * │
├───┼───┼───┼───┤
│ C │ 0 │ = │ / │
└───┴───┴───┴───┘
```

---

## Software & Libraries

| Library / Tool | How to Install | Purpose |
|---|---|---|
| `LiquidCrystal_I2C` | Arduino Library Manager | Control LCD over I2C protocol |
| `Keypad` | Arduino Library Manager | Scan and read matrix keypad |
| ESP32 Board Package | Boards Manager → Espressif Systems | ESP32 microcontroller support |

### Installing Libraries in Arduino IDE

1. Open **Arduino IDE** → go to **Tools → Manage Libraries...**
2. Search `LiquidCrystal I2C` → select the one by **Frank de Brabander** → **Install**
3. Search `Keypad` → select the one by **Mark Stanley, Alexander Brevig** → **Install**
4. Add ESP32 board support: go to **File → Preferences**, paste this URL into "Additional boards manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
5. Go to **Tools → Board → Boards Manager**, search `esp32`, install **esp32 by Espressif Systems**

---

## How It Works

The ESP32 continuously scans the keypad matrix to detect key presses.

### Key State Variables

```cpp
String num1 = "";               // First operand
String num2 = "";               // Second operand
char   op   = 0;                // Operator: +, -, *, /
bool   secondNumber = false;    // Currently entering num2?
bool   justCalculated = false;  // Just pressed = ?
```

### Processing Flow

1. **Scan keypad** — ESP32 reads all 16 keys continuously via row-column matrix
2. **Enter num1** — Digit keys are concatenated into a string, max 8 characters
3. **Select operator** — Records `op`, switches to num2 input mode
4. **Enter num2** — Same as num1; press `-` first to enter a negative number
5. **Press `=`** — Calculates result, shows expression on line 1 and result on line 2

### Special Handling

```cpp
// Avoid showing "8.00" for integer results
if (result == (long)result)
    lcd.print((long)result);   // displays: 8
else
    lcd.print(result, 2);      // displays: 0.33

// Division by zero guard
if (op == '/' && b == 0) {
    lcd.print("Error: Div/0");
    return;
}
```

---

## Example

**Input:**
```
12 + 3 =
```

**LCD Display:**
```
Line 1: 12+3
Line 2: = 15
```

---

## File Structure

```
esp32-calculator/
├── CalculatorESP32.ino   # Main source file
└── README.md             # This file
```

---

## Future Improvements

- [ ] Decimal number support (add `.` key)
- [ ] Scientific calculator functions (`sqrt`, `pow`, etc.)
- [ ] Calculation history
- [ ] OLED display version
- [ ] Web-based calculator using ESP32 WiFi
- [ ] Multi-decimal result precision control

---

## Author

Built using ESP32 and the Arduino framework for embedded systems learning.
