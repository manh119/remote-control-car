/*
 * ESP32 Car Controller
 * 
 * Bluetooth-controlled robot car with ESP32
 * Compatible with React Native app using protocol: %COMMAND#
 * 
 * Features:
 * - Manual control (Forward, Backward, Left, Right, Stop)
 * - 3 speed levels (Low, Medium, High)
 * - Auto mode with ultrasonic obstacle avoidance (optional)
 * - Line following mode with IR sensors (optional)
 * 
 * Hardware Requirements:
 * - ESP32 DevKit
 * - L298N or L293D Motor Driver
 * - 4x DC Motors
 * - Power supply (7.4V recommended)
 * - Optional: HC-SR04 Ultrasonic, IR sensors
 * 
 * Author: Generated for remote-control-car project
 * Date: 2026
 */

#include "config.h"
#include "motor_control.h"
#include "bluetooth_handler.h"

void setup() {
  // Initialize Serial for debugging
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println("ESP32 Car Controller Starting...");
  
  // Setup motors
  setupMotors();
  Serial.println("Motors initialized");
  
  // Setup Bluetooth
  setupBluetooth();
  
  // Optional: Setup ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Optional: Setup IR sensors
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_CENTER, INPUT);
  pinMode(IR_RIGHT, INPUT);
  
  // Optional: Setup LED and buzzer
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  Serial.println("Setup complete! Ready to receive commands.");
  
  // Blink LED to indicate ready
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  // Handle incoming Bluetooth commands
  handleBluetoothData();
  
  // Update current mode (auto/line follow)
  updateCurrentMode();
  
  // Small delay to prevent overwhelming the processor
  delay(10);
}
