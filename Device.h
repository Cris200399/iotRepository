#ifndef DEVICE_H
#define DEVICE_H

#include <Arduino.h>
#include "WeightSensor.h"
#include "HeartRateSensor.h"
#include "DisplayActuator.h"
#include "LedController.h"

/**
 * @class Device
 * @brief Main orchestrator for IoT device components
 * 
 * This class follows the Facade pattern, providing a unified
 * interface to coordinate all sensors and actuators.
 */
class Device {
private:
  // Sensor objects
  WeightSensor weightSensor;
  HeartRateSensor heartRateSensor;
  
  // Actuator objects
  DisplayActuator displayActuator;
  LedActuator ledActuator;
  
  // Current state variables
  float currentWeight;
  int currentHeartRate;
  String healthStatus;
  
  // Private helper methods
  void updateHealthStatus();
  void printWelcomeMessage();
  void printCurrentReadings();

public:
  /**
   * @brief Constructor - initializes device object
   */
  Device();
  
  /**
   * @brief Setup method - initializes all components
   * Called once at startup from setup() function
   */
  void setup();
  
  /**
   * @brief Main loop method - executes continuously
   * Reads sensors and updates actuators
   */
  void loop();
};

#endif // DEVICE_H