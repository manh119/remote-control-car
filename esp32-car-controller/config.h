#ifndef CONFIG_H
#define CONFIG_H

// Bluetooth Configuration
#define BT_DEVICE_NAME "ESP32_CAR"
#define SERIAL_BAUD_RATE 115200

// Motor A (Left side motors)
#define ENA 14  // PWM pin for speed control
#define IN1 27  // Direction pin 1
#define IN2 26  // Direction pin 2

// Motor B (Right side motors)
#define ENB 12  // PWM pin for speed control
#define IN3 25  // Direction pin 1
#define IN4 33  // Direction pin 2

// PWM Configuration
#define PWM_FREQ 5000      // 5 KHz
#define PWM_RESOLUTION 8   // 8-bit resolution (0-255)
#define PWM_CHANNEL_A 0    // PWM channel for Motor A
#define PWM_CHANNEL_B 1    // PWM channel for Motor B

// Speed Levels (0-255)
#define SPEED_LOW 77       // 30% power
#define SPEED_MEDIUM 153   // 60% power
#define SPEED_HIGH 255     // 100% power

// Default speed
#define DEFAULT_SPEED SPEED_MEDIUM

// Optional: Ultrasonic Sensor (for Auto mode)
#define TRIG_PIN 5
#define ECHO_PIN 18
#define SAFE_DISTANCE 20   // cm

// Optional: IR Sensors (for Line Following mode)
#define IR_LEFT 19
#define IR_CENTER 21
#define IR_RIGHT 22

// Optional: LED and Buzzer
#define LED_PIN 2
#define BUZZER_PIN 23

// Command Protocol
#define CMD_START '%'
#define CMD_END '#'
#define CMD_BUFFER_SIZE 10

#endif
