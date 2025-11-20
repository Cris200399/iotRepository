/*****************************************************************
 * ***************************************************************
 * ****     SMART LIFEWATCHING - LIFEMONITOR DEVICE          *****
 * ****                                                      *****
 * ****  Author: Rondon Añanos, Cristopher                  *****
 * ****  Company: Smart LifeMonitor, Inc.                   *****
 * ****  Course: Desarrollo de Soluciones IoT               *****
 * ****  Institution: Universidad Peruana de Ciencias        *****
 * ****                Aplicadas (UPC)                       *****
 * ****  Date: November 19, 2024                            *****
 * ****  Version: 1.0                                       *****
 * ***************************************************************
 * 
 * @file sketch.ino
 * @brief Main entry point for LifeWatching IoT Device
 * 
 * @description
 * This sketch initializes the Device object and delegates all
 * initialization and execution logic following ModestIoT pattern.
 * The device monitors patient's weight and heart rate, providing
 * visual feedback through LEDs and LCD display.
 */

#include "Device.h"

// Global device instance following ModestIoT pattern
Device device;

/**
 * @brief Setup function - executes once at startup
 * Initializes all sensors, actuators and communication
 */
void setup() {
  device.setup();
}

/**
 * @brief Main loop - executes continuously
 * Handles sensor reading and actuator updates
 */
void loop() {
  device.loop();
}