# STM32 LCD Hello World

A minimal example demonstrating I2C LCD display functionality on STM32 using the SILAS/Arduino framework.

## Features

- **I2C LCD Initialization**: Auto-detects and initializes 16x2 display
- **Backlight Control**: Enables display backlight
- **Dual-Line Output**: Shows different messages on row 0 and row 1
- **STM32 Compatible**: Works with STM32 boards in Arduino IDE
- **Simple & Tested**: Perfect for verifying I2C connections

## Hardware Required

- STM32 development board (Blue Pill, Black Pill, Nucleo, etc.)
- I2C LCD module (16x2 with PCF8574 I2C backpack)
- 4x jumper wires
- USB cable for programming

## Wiring Diagram

```
STM32      →    I2C LCD Module
3.3V       →    VCC (or 5V if level shifted)
GND        →    GND
PB6 (SCL)  →    SCL
PB7 (SDA)  →    SDA

Note: I2C pins vary by STM32 model:
- Blue Pill: PB6 (SCL), PB7 (SDA)
- Black Pill: PB6 (SCL), PB7 (SDA)
- Nucleo: Check pinout for your specific board
```

## Library Requirements

Install via Arduino Library Manager:

- **LiquidCrystal I2C** by Frank de Brabander

Or manually install from:

```
https://github.com/fdebrabander/Arduino-LiquidCrystal-I2C-library
```

## Common I2C Addresses

Most modules use either:

- `0x27` (default in code)
- `0x3F` (alternative)

If display doesn't work, try changing:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Try 0x3F instead
```

## Installation

1. **STM32 Board Support**:
   - Add STM32 boards to Arduino IDE
   - Tools → Board → Board Manager → Install "STM32 Cores"

2. **Install Library**:
   - Sketch → Include Library → Manage Libraries
   - Search and install "LiquidCrystal I2C"

3. **Upload Code**:
   - Select your STM32 board
   - Select correct port
   - Upload and observe LCD

## Expected Output

After upload, LCD should display:

```
Line 0: Hello, Zebbi!
Line 1: STM32 SILAS
```

## Troubleshooting

| Problem            | Solution                       |
| ------------------ | ------------------------------ |
| Blank display      | Check I2C address (try 0x3F)   |
| Garbage characters | Verify baud rate; check wiring |
| No backlight       | Check VCC/GND connections      |
| I2C not found      | Add pull-up resistors (4.7kΩ)  |
| STM32 not detected | Install STM32 core properly    |

## I2C Scanner Helper

Add this temporary code to find your LCD address:

```cpp
#include <Wire.h>
void setup() {
  Wire.begin();
  Serial.begin(9600);
  for(byte addr=1; addr<127; addr++) {
    Wire.beginTransmission(addr);
    if(Wire.endTransmission() == 0) {
      Serial.print("Found at: 0x");
      Serial.println(addr, HEX);
    }
  }
}
void loop() {}
```

## Customization

### Change Messages

```cpp
lcd.print("Your Text Here");
```

### Add Scrolling Text

```cpp
for (int i = 0; i < 10; i++) {
  lcd.scrollDisplayLeft();
  delay(500);
}
```

### Create Custom Characters

```cpp
byte heart[8] = {0b00000, 0b01010, 0b11111, 0b11111,
                 0b01110, 0b00100, 0b00000, 0b00000};
lcd.createChar(0, heart);
lcd.write(byte(0));
```

## STM32-Specific Notes

- **I2C Speed**: Default 100kHz works fine for LCD
- **Voltage Levels**: Most STM32 are 3.3V, ensure LCD module is 3.3V compatible or use level shifters
- **Pin Mapping**: Check your specific STM32 pinout for SCL/SDA

## Applications

- Project status displays
- Menu systems
- Sensor readouts
- Debug information
- User interfaces

## License

MIT - Free for learning and modification

```

```
