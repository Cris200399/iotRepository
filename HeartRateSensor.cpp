#include "HeartRateSensor.h"

HeartRateSensor::HeartRateSensor() 
  : minBPM(40),
    maxBPM(150),
    currentBPM(75),
    lastUpdate(0) {
}

/**
 * @brief Initializes heart rate sensor
 * 
 * Configures analog pin and seeds random generator
 * for simulation purposes.
 */
void HeartRateSensor::begin() {
  pinMode(HEART_RATE_PIN, INPUT);
  
  // Seed random generator for realistic simulation
  randomSeed(analogRead(A1));
  
  Serial.println("[HeartRateSensor] Initialized successfully");
  Serial.println("[HeartRateSensor] NOTE: Using simulated data for prototype");
}

/**
 * @brief Reads current heart rate
 * @return Current heart rate in PPM (beats per minute)
 * 
 * For prototype: generates simulated realistic values.
 * In production: implement actual pulse detection algorithm.
 */
int HeartRateSensor::readHeartRate() {
  return simulateHeartRate();
}

/**
 * @brief Simulates realistic heart rate readings
 * @return Simulated BPM value
 * 
 * Generates values that trigger all three LED states:
 * - Occasionally < 60 (LOW - Blue LED)
 * - Mostly 60-100 (NORMAL - Green LED)
 * - Occasionally > 100 (HIGH - Red LED)
 */
int HeartRateSensor::simulateHeartRate() {
  // Add small random variation (-5 to +5 BPM)
  int variation = random(-5, 6);
  currentBPM += variation;
  
  // Periodically generate LOW heart rate (<60) - 10% chance
  if (random(0, 10) == 0) {
    currentBPM = random(45, 60);
  }
  
  // Periodically generate HIGH heart rate (>100) - 15% chance
  else if (random(0, 7) == 0) {
    currentBPM = random(101, 130);
  }
  
  // Most of the time: NORMAL range (60-100)
  else if (currentBPM < 60 || currentBPM > 100) {
    // Gradually return to normal range
    if (currentBPM < 70) {
      currentBPM = random(60, 80);
    } else if (currentBPM > 100) {
      currentBPM = random(75, 95);
    }
  }
  
  // Keep within realistic physiological bounds
  if (currentBPM < minBPM) {
    currentBPM = minBPM;
  }
  if (currentBPM > maxBPM) {
    currentBPM = maxBPM;
  }
  
  return currentBPM;
}