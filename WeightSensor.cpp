#include "WeightSensor.h"

WeightSensor::WeightSensor() 
  : calibrationFactor(-7050.0) {
}

/**
 * @brief Initializes HX711 sensor
 * 
 * Sets up communication pins and applies calibration.
 * Performs initial tare (zero reset).
 */
void WeightSensor::begin() {
  scale.begin(HX711_DOUT_PIN, HX711_SCK_PIN);
  
  // Check if HX711 is connected
  if (scale.is_ready()) {
    Serial.println("[WeightSensor] HX711 initialized successfully");
    
    // Apply calibration factor
    scale.set_scale(calibrationFactor);
    
    // Reset scale to zero
    scale.tare();
    Serial.println("[WeightSensor] Scale calibrated and zeroed");
  } else {
    Serial.println("[WeightSensor] ERROR: HX711 not found!");
  }
}

/**
 * @brief Reads current weight from load cell
 * @return Weight in kilograms
 * 
 * Takes average of 5 readings for stability.
 * Simulates realistic weight variation for prototyping.
 */
float WeightSensor::readWeight() {
  float weight = 0.0;
  
  if (scale.is_ready()) {
    // Get average of 5 readings for stability
    weight = scale.get_units(5);
    
    // For prototyping: simulate realistic weight variations
    // In production, remove this simulation
    weight = 70.0 + random(-100, 200) / 10.0; // Range: 60-90 kg
    
    // Ensure non-negative weight
    if (weight < 0) {
      weight = 0.0;
    }
  } else {
    Serial.println("[WeightSensor] WARNING: Sensor not ready");
    weight = 0.0;
  }
  
  return weight;
}

/**
 * @brief Performs tare operation (reset to zero)
 * 
 * Should be called when scale is empty to calibrate zero point.
 */
void WeightSensor::tare() {
  if (scale.is_ready()) {
    scale.tare();
    Serial.println("[WeightSensor] Scale tared (reset to zero)");
  }
}