#ifndef BLUETOOTH_HANDLER_H
#define BLUETOOTH_HANDLER_H

#include "BluetoothSerial.h"
#include "config.h"
#include "motor_control.h"

BluetoothSerial SerialBT;

// Command buffer
char commandBuffer[CMD_BUFFER_SIZE];
int bufferIndex = 0;
bool commandStarted = false;

// Current mode
enum ControlMode {
  MANUAL,
  AUTO,
  LINE_FOLLOW
};

ControlMode currentMode = MANUAL;

void setupBluetooth() {
  if (!SerialBT.begin(BT_DEVICE_NAME)) {
    Serial.println("Bluetooth initialization failed!");
    while(1);
  }
  Serial.print("Bluetooth device started: ");
  Serial.println(BT_DEVICE_NAME);
  Serial.println("Ready to pair!");
}

void processCommand(char cmd) {
  Serial.print("Processing command: ");
  Serial.println(cmd);
  
  switch(cmd) {
    // Movement commands
    case 'F':
      if (currentMode == MANUAL) {
        moveForward();
        SerialBT.println("OK");
      }
      break;
      
    case 'B':
      if (currentMode == MANUAL) {
        moveBackward();
        SerialBT.println("OK");
      }
      break;
      
    case 'L':
      if (currentMode == MANUAL) {
        turnLeft();
        SerialBT.println("OK");
      }
      break;
      
    case 'R':
      if (currentMode == MANUAL) {
        turnRight();
        SerialBT.println("OK");
      }
      break;
      
    case 'S':
      stopMotors();
      currentMode = MANUAL;
      SerialBT.println("OK");
      break;
      
    // Speed commands
    case '1':
      setMotorSpeed(SPEED_LOW);
      SerialBT.println("OK");
      break;
      
    case '2':
      setMotorSpeed(SPEED_MEDIUM);
      SerialBT.println("OK");
      break;
      
    case '3':
      setMotorSpeed(SPEED_HIGH);
      SerialBT.println("OK");
      break;
      
    // Mode commands
    case 'A':
      currentMode = AUTO;
      Serial.println("Auto mode activated");
      SerialBT.println("OK");
      break;
      
    case 'T':
      currentMode = LINE_FOLLOW;
      Serial.println("Line follow mode activated");
      SerialBT.println("OK");
      break;
      
    default:
      Serial.println("Unknown command");
      SerialBT.println("ERR");
      break;
  }
}

void handleBluetoothData() {
  while (SerialBT.available()) {
    char inChar = SerialBT.read();
    
    // Check for command start
    if (inChar == CMD_START) {
      commandStarted = true;
      bufferIndex = 0;
      continue;
    }
    
    // Check for command end
    if (inChar == CMD_END) {
      if (commandStarted && bufferIndex > 0) {
        commandBuffer[bufferIndex] = '\0';
        processCommand(commandBuffer[0]);
      }
      commandStarted = false;
      bufferIndex = 0;
      continue;
    }
    
    // Build command
    if (commandStarted && bufferIndex < CMD_BUFFER_SIZE - 1) {
      commandBuffer[bufferIndex++] = inChar;
    }
  }
}

void updateCurrentMode() {
  switch(currentMode) {
    case AUTO:
      autoMode();
      break;
      
    case LINE_FOLLOW:
      lineFollowMode();
      break;
      
    case MANUAL:
      // Manual mode is handled by Bluetooth commands
      break;
  }
}

#endif
