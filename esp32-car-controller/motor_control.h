#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include "config.h"

// Current speed setting
int currentSpeed = DEFAULT_SPEED;

// Motor control functions
void setupMotors() {
  // Configure motor control pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Configure PWM channels
  ledcSetup(PWM_CHANNEL_A, PWM_FREQ, PWM_RESOLUTION);
  ledcSetup(PWM_CHANNEL_B, PWM_FREQ, PWM_RESOLUTION);
  
  // Attach PWM channels to pins
  ledcAttachPin(ENA, PWM_CHANNEL_A);
  ledcAttachPin(ENB, PWM_CHANNEL_B);
  
  // Initialize motors to stop
  stopMotors();
}

void setMotorSpeed(int speed) {
  currentSpeed = constrain(speed, 0, 255);
  Serial.print("Speed set to: ");
  Serial.println(currentSpeed);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, currentSpeed);
  ledcWrite(PWM_CHANNEL_B, currentSpeed);
  Serial.println("Moving Forward");
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(PWM_CHANNEL_A, currentSpeed);
  ledcWrite(PWM_CHANNEL_B, currentSpeed);
  Serial.println("Moving Backward");
}

void turnLeft() {
  // Left motors stop/slow, right motors forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, 0);
  ledcWrite(PWM_CHANNEL_B, currentSpeed);
  Serial.println("Turning Left");
}

void turnRight() {
  // Right motors stop/slow, left motors forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, currentSpeed);
  ledcWrite(PWM_CHANNEL_B, 0);
  Serial.println("Turning Right");
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, 0);
  ledcWrite(PWM_CHANNEL_B, 0);
  Serial.println("Motors Stopped");
}

// Optional: Get distance from ultrasonic sensor
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2; // Convert to cm
  return distance;
}

// Auto mode with obstacle avoidance
void autoMode() {
  long distance = getDistance();
  
  if (distance > SAFE_DISTANCE) {
    moveForward();
  } else {
    stopMotors();
    delay(200);
    moveBackward();
    delay(300);
    
    // Try turning right
    turnRight();
    delay(500);
  }
}

// Line following mode
void lineFollowMode() {
  int leftSensor = digitalRead(IR_LEFT);
  int centerSensor = digitalRead(IR_CENTER);
  int rightSensor = digitalRead(IR_RIGHT);
  
  // Black line detection (assuming sensors return LOW on black line)
  if (centerSensor == LOW) {
    // On line, go straight
    moveForward();
  } else if (leftSensor == LOW) {
    // Line on left, turn left
    turnLeft();
  } else if (rightSensor == LOW) {
    // Line on right, turn right
    turnRight();
  } else {
    // Lost line, stop
    stopMotors();
  }
}

#endif
