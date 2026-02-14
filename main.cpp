#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Initialize the LCD
  lcd.init();
  
  // Turn on the backlight
  lcd.backlight();

  // Print a message to the LCD
  lcd.setCursor(0, 0); // Column 0, Row 0
  lcd.print("Hello, Zebbi!");
  
  lcd.setCursor(0, 1); // Column 0, Row 1
  lcd.print("STM32 SILAS");
}

void loop() {
  // zebi
}