#include "LedController.h"

LedActuator::LedActuator() {
}

/**
 * @brief Initializes all LED pins as outputs
 * 
 * Configures 4 digital pins and ensures all LEDs
 * start in OFF state.
 */
void LedActuator::begin() {
  // Configure all LED pins as outputs
  pinMode(LED_WEIGHT_BLUE_PIN, OUTPUT);
  pinMode(LED_HEART_BLUE_PIN, OUTPUT);
  pinMode(LED_HEART_GREEN_PIN, OUTPUT);
  pinMode(LED_HEART_RED_PIN, OUTPUT);
  
  // Turn off all LEDs initially
  digitalWrite(LED_WEIGHT_BLUE_PIN, LOW);
  turnOffAllHeartLeds();
  
  Serial.println("[LedActuator] 4 LED indicators initialized");
  Serial.println("[LedActuator] Weight LED: Pin 8 (Blue)");
  Serial.println("[LedActuator] Heart LEDs: Pins 9-11 (Blue/Green/Red)");
}

/**
 * @brief Updates weight alert LED based on threshold
 * @param weight Current patient weight in kg
 * 
 * Rule: Blue LED ON when weight > 80kg
 * This provides immediate visual feedback for weight alerts.
 */
void LedActuator::updateWeightLed(float weight) {
  if (weight > 80.0) {
    digitalWrite(LED_WEIGHT_BLUE_PIN, HIGH);  // Turn ON blue LED
  } else {
    digitalWrite(LED_WEIGHT_BLUE_PIN, LOW);   // Turn OFF blue LED
  }
}

/**
 * @brief Updates heart rate status LEDs
 * @param heartRate Current heart rate in PPM
 * 
 * Rules (mutually exclusive - only one LED ON at a time):
 * 1. Blue LED: < 60 PPM (Low/Bradycardia)
 * 2. Green LED: 60-100 PPM (Normal range)
 * 3. Red LED: > 100 PPM (High/Tachycardia)
 */
void LedActuator::updateHeartRateLeds(int heartRate) {
  // First, turn off all heart rate LEDs
  turnOffAllHeartLeds();
  
  // Then activate appropriate LED based on heart rate
  if (heartRate < 60) {
    // LOW heart rate - Bradycardia
    digitalWrite(LED_HEART_BLUE_PIN, HIGH);
  } 
  else if (heartRate >= 60 && heartRate <= 100) {
    // NORMAL heart rate
    digitalWrite(LED_HEART_GREEN_PIN, HIGH);
  } 
  else {
    // HIGH heart rate - Tachycardia
    digitalWrite(LED_HEART_RED_PIN, HIGH);
  }
}

/**
 * @brief Turns off all heart rate LEDs
 * 
 * Private helper method to ensure only one heart rate LED
 * is active at any given time, providing clear status indication.
 */
void LedActuator::turnOffAllHeartLeds() {
  digitalWrite(LED_HEART_BLUE_PIN, LOW);
  digitalWrite(LED_HEART_GREEN_PIN, LOW);
  digitalWrite(LED_HEART_RED_PIN, LOW);
}