/*****************************************************************
 * @file Device.cpp
 * @brief Implementation of main device controller
 * @author [TU NOMBRE COMPLETO AQUÍ]
 * @company Smart LifeMonitor, Inc.
 * @date November 19, 2024
 */

#include "Device.h"

/**
 * @brief Constructor - initializes member variables
 */
Device::Device() 
  : weightSensor(),
    heartRateSensor(),
    displayActuator(),
    ledActuator(),
    currentWeight(0.0),
    currentHeartRate(0),
    healthStatus("NORMAL") {
}

/**
 * @brief Initial setup of all device components
 * 
 * Initializes serial communication, sensors, and actuators.
 * Displays welcome message on console and LCD screen.
 */
void Device::setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  
  // Print welcome message to serial console
  printWelcomeMessage();
  
  // Initialize sensors
  Serial.println("Initializing sensors...");
  weightSensor.begin();
  heartRateSensor.begin();
  
  // Initialize actuators
  Serial.println("Initializing actuators...");
  displayActuator.begin();
  ledActuator.begin();
  
  // Display welcome screen on LCD
  displayActuator.showWelcome();
  delay(3000); // Show welcome for 3 seconds
  
  Serial.println("\n========================================");
  Serial.println("System initialized successfully!");
  Serial.println("Starting health monitoring...");
  Serial.println("========================================\n");
}

/**
 * @brief Main execution loop
 * 
 * Continuously:
 * 1. Reads weight sensor
 * 2. Reads heart rate sensor
 * 3. Determines health status
 * 4. Updates display with current values
 * 5. Updates LED indicators
 * 6. Prints readings to serial console
 */
void Device::loop() {
  // Read all sensors
  currentWeight = weightSensor.readWeight();
  currentHeartRate = heartRateSensor.readHeartRate();
  
  // Determine health status based on heart rate
  updateHealthStatus();
  
  // Update display with current values
  displayActuator.updateDisplay(currentWeight, currentHeartRate, healthStatus);
  
  // Update LED indicators
  ledActuator.updateWeightLed(currentWeight);
  ledActuator.updateHeartRateLeds(currentHeartRate);
  
  // Print current readings to serial console
  printCurrentReadings();
  
  // Wait 500ms before next reading (2 readings per second)
  delay(500);
}

/**
 * @brief Determines health status based on heart rate
 * 
 * Classification:
 * - LOW: < 60 PPM (Bradycardia)
 * - NORMAL: 60-100 PPM
 * - HIGH: > 100 PPM (Tachycardia)
 */
void Device::updateHealthStatus() {
  if (currentHeartRate < 60) {
    healthStatus = "LOW";
  } else if (currentHeartRate >= 60 && currentHeartRate <= 100) {
    healthStatus = "NORMAL";
  } else {
    healthStatus = "HIGH";
  }
}

/**
 * @brief Prints welcome message to serial console
 * 
 * Displays company information and developer credits
 */
void Device::printWelcomeMessage() {
  Serial.println("\n\n");
  Serial.println("========================================");
  Serial.println("========================================");
  Serial.println("                                        ");
  Serial.println("    SMART LIFEMONITOR, INC.            ");
  Serial.println("    LifeWatching Device v1.0           ");
  Serial.println("                                        ");
  Serial.println("========================================");
  Serial.println("========================================");
  Serial.println("");
  Serial.println("Developer: Cristopher Rondon Añaños");
  Serial.println("Team: IoT Development C Team");
  Serial.println("Institution: Universidad Peruana de");
  Serial.println("             Ciencias Aplicadas (UPC)");
  Serial.println("Date: November 19, 2024");
  Serial.println("");
  Serial.println("========================================");
  Serial.println("");
}

/**
 * @brief Prints current sensor readings to console
 * 
 * Format: Weight: XX.X kg | Heart Rate: XXX PPM | Status: XXXXX
 */
void Device::printCurrentReadings() {
  Serial.print("Weight: ");
  Serial.print(currentWeight, 1);
  Serial.print(" kg | ");
  
  Serial.print("Heart Rate: ");
  Serial.print(currentHeartRate);
  Serial.print(" PPM | ");
  
  Serial.print("Status: ");
  Serial.println(healthStatus);
  
  // Add warning indicators for abnormal values
  if (currentWeight > 80.0) {
    Serial.println("  [!] WARNING: Weight above threshold (>80kg)");
  }
  
  if (healthStatus == "LOW") {
    Serial.println("  [!] ALERT: Bradycardia detected (<60 PPM)");
  } else if (healthStatus == "HIGH") {
    Serial.println("  [!] ALERT: Tachycardia detected (>100 PPM)");
  }
  
  Serial.println();
}