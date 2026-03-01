# ESP32 Car Controller - Arduino Code

Bluetooth-controlled robot car using ESP32 and L298N motor driver.

## Features

- ✅ Bluetooth Classic communication
- ✅ Manual control (Forward, Backward, Left, Right, Stop)
- ✅ 3-speed levels (Low 30%, Medium 60%, High 100%)
- ✅ Auto mode with ultrasonic obstacle avoidance (optional)
- ✅ Line following mode with IR sensors (optional)
- ✅ Compatible with React Native app using `%COMMAND#` protocol

## Hardware Requirements

### Minimum Setup (Basic Manual Control)

1. **ESP32 DevKit** (ESP32-WROOM-32 or similar)
2. **L298N Motor Driver** (or L293D)
3. **4x DC Motors** (3-6V)
4. **Chassis with wheels**
5. **Power Supply**: 
   - 7.4V (2S LiPo battery) recommended
   - Or 6x AA batteries (9V)
6. **Jumper wires**

### Optional Components

- **HC-SR04 Ultrasonic Sensor** (for auto mode)
- **3x IR Sensors** (for line following)
- **LED** (status indicator)
- **Buzzer** (audio feedback)

## Pin Connections

### L298N Motor Driver Connections

```
ESP32 Pin  →  L298N Pin    Function
─────────────────────────────────────
GPIO 14    →  ENA          Motor A Speed (PWM)
GPIO 27    →  IN1          Motor A Direction
GPIO 26    →  IN2          Motor A Direction
GPIO 12    →  ENB          Motor B Speed (PWM)
GPIO 25    →  IN3          Motor B Direction
GPIO 33    →  IN4          Motor B Direction

L298N      →  Motors
─────────────────────────────────────
OUT1       →  Left Front Motor +
OUT2       →  Left Front Motor -
OUT3       →  Right Front Motor +
OUT4       →  Right Front Motor -

Power Connections:
─────────────────────────────────────
+12V       →  Battery + (7.4V)
GND        →  Battery - and ESP32 GND
+5V        →  ESP32 VIN (if not using USB)
```

### Optional Sensor Connections

**Ultrasonic Sensor (HC-SR04):**
```
GPIO 5     →  TRIG
GPIO 18    →  ECHO
VCC        →  5V
GND        →  GND
```

**IR Sensors (Line Following):**
```
GPIO 19    →  Left IR Sensor OUT
GPIO 21    →  Center IR Sensor OUT
GPIO 22    →  Right IR Sensor OUT
```

**LED & Buzzer:**
```
GPIO 2     →  LED + (with 220Ω resistor)
GPIO 23    →  Buzzer +
```

## Wiring Diagram

```
                    ┌──────────────┐
                    │   ESP32      │
                    │              │
         ┌──────────┤ GPIO 14 (ENA)├──────┐
         │  ┌───────┤ GPIO 27 (IN1)├────┐ │
         │  │  ┌────┤ GPIO 26 (IN2)├──┐ │ │
         │  │  │ ┌──┤ GPIO 12 (ENB)├┐ │ │ │
         │  │  │ │ ┌┤ GPIO 25 (IN3)││ │ │ │
         │  │  │ │ ││ GPIO 33 (IN4)│┤ │ │ │
         │  │  │ │ ││              │└┐│ │ │
         │  │  │ │ ││    GND       │ ││ │ │
         │  │  │ │ ││              │ ││ │ │
         │  │  │ │ │└──────────────┘ ││ │ │
         │  │  │ │ │                 ││ │ │
         │  │  │ │ │  ┌──────────┐  ││ │ │
         │  │  │ │ └──┤ENB   OUT3├──┘│ │ │
         │  │  │ └────┤IN4   OUT4├───┘ │ │
         │  │  └──────┤IN3       ├─────┘ │
         │  └─────────┤IN2   OUT1├───────┘
         └────────────┤IN1   OUT2├─────────┐
         ┌────────────┤ENA       ├───┐     │
         │            │          │   │     │
         │            │  L298N   │   │     │
         │            │          │   │     │
         │            │ +12V  5V │   │     │
         │            └──┬───┬───┘   │     │
         │               │   │       │     │
         │             ┌─┴───┴─┐   ┌─┴─┐ ┌─┴─┐
         │             │Battery│   │M_L│ │M_R│
         │             └───────┘   └───┘ └───┘
         │                          Left  Right
         └──────────────GND         Motors Motors
```

## Installation & Setup

### 1. Install Arduino IDE & ESP32 Support

1. Download and install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP32 board support:
   - Go to `File → Preferences`
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to `Tools → Board → Boards Manager`
   - Search for "ESP32" and install "esp32 by Espressif Systems"

### 2. Upload the Code

1. Open `esp32-car-controller.ino` in Arduino IDE
2. Select board: `Tools → Board → ESP32 Arduino → ESP32 Dev Module`
3. Select port: `Tools → Port → /dev/ttyUSB0` (or your ESP32 port)
4. Configure settings:
   - Upload Speed: `115200`
   - Flash Frequency: `80MHz`
   - Partition Scheme: `Default 4MB with spiffs`
5. Click `Upload` button (→)

### 3. Pair with Android Phone

1. Upload code to ESP32
2. Open Serial Monitor (`Tools → Serial Monitor`, 115200 baud)
3. You should see: "ESP32 Car Controller Starting..."
4. On your Android phone:
   - Go to `Settings → Bluetooth`
   - Search for devices
   - Find "ESP32_CAR" and pair (PIN: 1234 or no PIN required)

### 4. Test with React Native App

1. Open the React Native app
2. Tap "Conectar" button
3. Select "ESP32_CAR" from the list
4. Use directional buttons to control the car

## Configuration

Edit `config.h` to customize:

```cpp
// Change Bluetooth device name
#define BT_DEVICE_NAME "MY_CAR"

// Adjust motor pins if using different connections
#define ENA 14
#define IN1 27
// ...

// Adjust speed levels (0-255)
#define SPEED_LOW 77     // 30%
#define SPEED_MEDIUM 153 // 60%
#define SPEED_HIGH 255   // 100%
```

## Command Protocol

The ESP32 receives commands in the format: `%COMMAND#`

### Supported Commands

| Command | Action | Description |
|---------|--------|-------------|
| `%F#` | Forward | Both motors move forward |
| `%B#` | Backward | Both motors move backward |
| `%L#` | Left | Turn left (right motor on) |
| `%R#` | Right | Turn right (left motor on) |
| `%S#` | Stop | Stop all motors |
| `%1#` | Speed Low | Set speed to 30% |
| `%2#` | Speed Medium | Set speed to 60% |
| `%3#` | Speed High | Set speed to 100% |
| `%A#` | Auto Mode | Enable obstacle avoidance |
| `%T#` | Line Follow | Enable line tracking |

### Response Messages

The ESP32 sends back:
- `OK\n` - Command executed successfully
- `ERR\n` - Command failed or unknown

## Troubleshooting

### Car doesn't move

1. **Check power supply**: Battery voltage should be 6-12V
2. **Check motor connections**: Verify OUT1-4 on L298N are connected to motors
3. **Check GND connection**: ESP32 and L298N must share common ground
4. **Enable jumpers on L298N**: Make sure ENA/ENB jumpers are in place (if not using PWM pins)

### Bluetooth won't connect

1. **Check Serial Monitor**: Should show "Bluetooth device started: ESP32_CAR"
2. **Forget and re-pair**: Remove device from phone's Bluetooth settings and pair again
3. **Reset ESP32**: Press EN button to restart
4. **Check permissions**: Android app needs Bluetooth and Location permissions

### Motors run at wrong speed

1. **Adjust PWM values** in `config.h`: Increase `SPEED_LOW`, `SPEED_MEDIUM`, `SPEED_HIGH`
2. **Check battery voltage**: Low battery = slower motors
3. **Check motor driver**: Some motors need higher voltage

### Car turns when going straight

1. **Motors have different speeds**: This is normal for cheap DC motors
2. **Software fix**: Adjust PWM values in `motor_control.h` - add multiplier for slower motor
3. **Hardware fix**: Use encoders for closed-loop speed control

### Serial Monitor shows garbage characters

1. **Check baud rate**: Must be set to `115200`
2. **Select correct line ending**: Set to "Both NL & CR" or "Newline"

## Testing

### Test Motor Control (Without Bluetooth)

Add to `loop()` function temporarily:

```cpp
void loop() {
  moveForward();
  delay(2000);
  stopMotors();
  delay(1000);
  moveBackward();
  delay(2000);
  stopMotors();
  delay(1000);
}
```

### Test Bluetooth Communication

Open Serial Monitor and Serial Bluetooth Terminal app on phone. Send commands manually:
```
%F#  // Should move forward
%S#  // Should stop
%3#  // Should set high speed
```

## Advanced Customization

### Adjust Turn Behavior

For sharper turns, modify `motor_control.h`:

```cpp
void turnLeft() {
  // Sharper turn: left motors backward, right forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);  // Changed
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(PWM_CHANNEL_A, currentSpeed);
  ledcWrite(PWM_CHANNEL_B, currentSpeed);
}
```

### Add Gradual Acceleration

```cpp
void accelerate(int targetSpeed) {
  for (int i = 0; i <= targetSpeed; i += 5) {
    ledcWrite(PWM_CHANNEL_A, i);
    ledcWrite(PWM_CHANNEL_B, i);
    delay(20);
  }
}
```

### Enable Battery Monitoring

Add to `loop()`:

```cpp
void checkBattery() {
  int batteryVoltage = analogRead(34); // Connect battery through voltage divider
  if (batteryVoltage < 500) { // Adjust threshold
    SerialBT.println("BAT:LOW");
    digitalWrite(LED_PIN, HIGH); // Warning LED
  }
}
```

## Resources

- [ESP32 Arduino Core Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [L298N Motor Driver Datasheet](https://www.st.com/resource/en/datasheet/l298.pdf)
- [BluetoothSerial Library Examples](https://github.com/espressif/arduino-esp32/tree/master/libraries/BluetoothSerial)

## License

Open source - feel free to modify and use for your projects!
