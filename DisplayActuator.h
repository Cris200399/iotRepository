#ifndef DISPLAY_ACTUATOR_H
#define DISPLAY_ACTUATOR_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

// I2C address for LCD (try 0x27 or 0x3F if display doesn't work)
#define LCD_I2C_ADDRESS 0x27
#define LCD_COLUMNS 20
#define LCD_ROWS 4

/**
 * @class DisplayActuator
 * @brief Actuator class for LCD display control
 * 
 * Manages LCD 20x4 display showing patient health metrics
 * with formatted layout and status indicators.
 */
class DisplayActuator {
private:
  LiquidCrystal_I2C lcd;  // LCD I2C object
  
public:
  /**
   * @brief Constructor - initializes LCD object
   */
  DisplayActuator();
  
  /**
   * @brief Initializes LCD hardware
   */
  void begin();
  
  /**
   * @brief Shows welcome screen on startup
   */
  void showWelcome();
  
  /**
   * @brief Updates display with current health data
   * @param weight Current weight in kg
   * @param heartRate Current heart rate in PPM
   * @param status Health status string ("LOW", "NORMAL", "HIGH")
   */
  void updateDisplay(float weight, int heartRate, String status);
  
  /**
   * @brief Clears entire display
   */
  void clear();
};

#endif // DISPLAY_ACTUATOR_H