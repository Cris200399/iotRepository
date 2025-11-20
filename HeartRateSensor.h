#ifndef HEART_RATE_SENSOR_H
#define HEART_RATE_SENSOR_H

#include <Arduino.h>

// Pin definition for heart rate sensor (analog input)
#define HEART_RATE_PIN A0

/**
 * @class HeartRateSensor
 * @brief Sensor class for heart rate measurement
 * 
 * Provides simulated heart rate readings for prototyping.
 * Generates realistic values including occasional alerts.
 */
class HeartRateSensor {
private:
  int minBPM;               // Minimum BPM threshold
  int maxBPM;               // Maximum BPM threshold
  int currentBPM;           // Current heart rate value
  unsigned long lastUpdate; // Timestamp of last update
  
  /**
   * @brief Generates simulated heart rate value
   * @return Simulated BPM value
   */
  int simulateHeartRate();

public:
  /**
   * @brief Constructor with default BPM range
   */
  HeartRateSensor();
  
  /**
   * @brief Initializes sensor hardware
   */
  void begin();
  
  /**
   * @brief Reads current heart rate in PPM
   * @return Heart rate in beats per minute (PPM)
   */
  int readHeartRate();
};

#endif // HEART_RATE_SENSOR_H