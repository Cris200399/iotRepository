#include "DisplayActuator.h"

DisplayActuator::DisplayActuator() 
  : lcd(LCD_I2C_ADDRESS, LCD_COLUMNS, LCD_ROWS) {
}

/**
 * @brief Initializes LCD display
 * 
 * Sets up I2C communication, turns on backlight,
 * and clears screen.
 */
void DisplayActuator::begin() {
  lcd.init();           // Initialize LCD
  lcd.backlight();      // Turn on backlight
  lcd.clear();          // Clear screen
  
  Serial.println("[DisplayActuator] LCD 20x4 initialized");
}

/**
 * @brief Displays welcome screen on startup
 * 
 * Shows company branding and version information
 * for 3 seconds during initialization.
 */
void DisplayActuator::showWelcome() {
  lcd.clear();
  
  // Line 1: Main title centered
  lcd.setCursor(3, 0);
  lcd.print("LifeWatching");
  
  // Line 2: Subtitle centered
  lcd.setCursor(2, 1);
  lcd.print("Health Monitor");
  
  // Line 3: Company name
  lcd.setCursor(0, 2);
  lcd.print("Smart LifeMonitor");
  
  // Line 4: Version and year
  lcd.setCursor(4, 3);
  lcd.print("v1.0 - 2024");
}

/**
 * @brief Updates display with current health metrics
 * @param weight Patient weight in kilograms
 * @param heartRate Heart rate in PPM (beats per minute)
 * @param status Health status: "LOW", "NORMAL", or "HIGH"
 * 
 * Display Layout (20 columns x 4 rows):
 * ┌────────────────────┐
 * │ LifeWatching v1.0  │  Row 0: Header
 * │ Weight: 75.5 kg    │  Row 1: Weight measurement
 * │ Heart: 85 PPM      │  Row 2: Heart rate
 * │ Status: NORMAL  OK │  Row 3: Health status + indicator
 * └────────────────────┘
 */
void DisplayActuator::updateDisplay(float weight, int heartRate, String status) {
  lcd.clear();
  
  // ===== ROW 0: Header =====
  lcd.setCursor(0, 0);
  lcd.print("LifeWatching v1.0");
  
  // ===== ROW 1: Weight =====
  lcd.setCursor(0, 1);
  lcd.print("Weight: ");
  lcd.print(weight, 1);  // Display with 1 decimal place
  lcd.print(" kg");
  
  // Add weight alert indicator if > 80kg
  if (weight > 80.0) {
    lcd.setCursor(17, 1);
    lcd.print("!!!");  // Alert indicator
  }
  
  // ===== ROW 2: Heart Rate =====
  lcd.setCursor(0, 2);
  lcd.print("Heart: ");
  lcd.print(heartRate);
  lcd.print(" PPM");
  
  // ===== ROW 3: Status =====
  lcd.setCursor(0, 3);
  lcd.print("Status: ");
  lcd.print(status);
  
  // Add visual status indicator on right side
  lcd.setCursor(16, 3);
  if (status == "LOW") {
    lcd.print(" <<");  // Low indicator
  } else if (status == "NORMAL") {
    lcd.print(" OK");  // Normal indicator
  } else if (status == "HIGH") {
    lcd.print(" >>");  // High indicator
  }
}

/**
 * @brief Clears entire LCD screen
 */
void DisplayActuator::clear() {
  lcd.clear();
}