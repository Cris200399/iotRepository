#ifndef WEIGHT_SENSOR_H
#define WEIGHT_SENSOR_H

#include <Arduino.h>
#include "HX711.h"

// Pin definitions for HX711 connection
#define HX711_DOUT_PIN 3  // Data pin
#define HX711_SCK_PIN 2   // Clock pin

/**
 * @class WeightSensor
 * @brief Sensor class for weight measurement
 * 
 * Wraps HX711 library providing high-level interface
 * for weight reading and calibration.
 */
class WeightSensor {
private:
  HX711 scale;              // HX711 library object
  float calibrationFactor;   // Calibration constant for load cell
  
public:
  /**
   * @brief Constructor with default calibration
   */
  WeightSensor();
  
  /**
   * @brief Initializes sensor hardware
   */
  void begin();
  
  /**
   * @brief Reads current weight in kilograms
   * @return Weight value in kg (float)
   */
  float readWeight();
  
  /**
   * @brief Resets scale to zero (tare operation)
   */
  void tare();
};

#endif // WEIGHT_SENSOR_H