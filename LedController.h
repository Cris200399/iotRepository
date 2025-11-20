#ifndef LED_ACTUATOR_H
#define LED_ACTUATOR_H

#include <Arduino.h>

// LED Pin Definitions - Digital pins for LED control
#define LED_WEIGHT_BLUE_PIN 8    // Blue LED: Weight > 80kg
#define LED_HEART_BLUE_PIN 9     // Blue LED: Heart rate < 60 PPM
#define LED_HEART_GREEN_PIN 10   // Green LED: Heart rate 60-100 PPM
#define LED_HEART_RED_PIN 11     // Red LED: Heart rate > 100 PPM

/**
 * @class LedActuator
 * @brief Actuator class for LED indicator management
 * 
 * Manages 4 LEDs providing visual feedback:
 * - 1 Blue LED for weight alert (>80kg)
 * - 3 LEDs for heart rate status (Blue/Green/Red)
 */
class LedActuator {
private:
  /**
   * @brief Turns off all heart rate LEDs
   * Helper method to ensure only one heart LED is active
   */
  void turnOffAllHeartLeds();
  
public:
  /**
   * @brief Constructor
   */
  LedActuator();
  
  /**
   * @brief Initializes all LED pins
   */
  void begin();
  
  /**
   * @brief Updates weight alert LED
   * @param weight Current weight in kg
   * 
   * Blue LED ON if weight > 80kg, OFF otherwise
   */
  void updateWeightLed(float weight);
  
  /**
   * @brief Updates heart rate status LEDs
   * @param heartRate Current heart rate in PPM
   * 
   * LED behavior:
   * - Blue: < 60 PPM (Bradycardia)
   * - Green: 60-100 PPM (Normal)
   * - Red: > 100 PPM (Tachycardia)
   */
  void updateHeartRateLeds(int heartRate);
};

#endif // LED_ACTUATOR_H