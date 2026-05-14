# ESP32 Calculator with 4x4 Keypad and LCD I2C

A simple embedded calculator built using ESP32, 4x4 matrix keypad, and 16x2 LCD with I2C module.

## Features

- Basic arithmetic operations:
  - Addition (+)
  - Subtraction (-)
  - Multiplication (*)
  - Division (/)

- Support negative numbers
- Prevent division by zero
- Continuous calculations after "="
- Display expression and result on LCD
- Input through 4x4 matrix keypad

---

## Hardware Components

| Component | Quantity |
|---|---|
| ESP32 Dev Module | 1 |
| 16x2 LCD with I2C | 1 |
| 4x4 Matrix Keypad | 1 |
| Breadboard | 1 |
| Jumper Wires | Several |

---

## Circuit Connections

### LCD I2C → ESP32

| LCD Pin | ESP32 Pin |
|---|---|
| GND | GND |
| VCC | 5V |
| SDA | GPIO21 |
| SCL | GPIO22 |

### Keypad → ESP32

| Keypad Pin | ESP32 Pin |
|---|---|
| R1 | GPIO13 |
| R2 | GPIO12 |
| R3 | GPIO14 |
| R4 | GPIO27 |
| C1 | GPIO26 |
| C2 | GPIO25 |
| C3 | GPIO33 |
| C4 | GPIO32 |

---

## Software

- Arduino IDE
- ESP32 Board Package by Espressif
- Libraries:
  - LiquidCrystal_I2C
  - Keypad

---

## How It Works

The ESP32 scans the keypad matrix continuously to detect pressed keys.

The calculator logic uses:
- `num1` for the first operand
- `num2` for the second operand
- `op` for the arithmetic operator

When the user presses `=`, the ESP32 performs the calculation and displays the result on the LCD.

The system also supports:
- negative numbers
- chained calculations
- error handling for division by zero

---

## Example

Input:

12 + 3 =

Output:

15

---

## File Structure

```text
CalculatorESP32/
├── CalculatorESP32.ino
└── README.md
```

---

## Future Improvements

- Decimal number support
- Scientific calculator functions
- Calculation history
- OLED display version
- Web-based calculator using ESP32 WiFi

---

## Author

Built using ESP32 and Arduino framework for embedded systems learning.
