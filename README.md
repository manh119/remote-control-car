# ESP32 Remote Control Car 🚗

Bluetooth-controlled robot car project using ESP32 and React Native (Expo). Control your car wirelessly from your Android phone with real-time directional controls and adjustable speed.

## ✨ Features

### Mobile App (React Native + Expo)
- 🎮 **Intuitive Control Interface** - Directional arrow buttons (Forward, Backward, Left, Right)
- ⚡ **3 Speed Levels** - Low (30%), Medium (60%), High (100%)
- 📳 **Haptic Feedback** - Feel every button press for better control
- 🎨 **Visual Feedback** - Buttons highlight when pressed
- 📱 **Auto-Connect** - Automatically find and connect to your car
- 🔌 **Connection Status** - Real-time connection indicator
- 🌓 **Dark Mode Support** - Adapts to phone theme

### ESP32 Controller
- 📡 **Bluetooth Classic** - Reliable wireless communication
- 🎯 **PWM Motor Control** - Smooth speed adjustment
- 🚦 **Multiple Modes** - Manual, Auto (obstacle avoidance), Line Follow
- ⚙️ **Configurable Pins** - Easy hardware customization
- 🔋 **Battery Monitoring** (optional) - Track power levels
- 🛡️ **Safety Features** - Auto-stop on disconnect

## 📸 Screenshots

*[Add your screenshots here after building]*

## 🛠️ Hardware Requirements

### Essential Components
- **ESP32 DevKit** (ESP32-WROOM-32)
- **L298N Motor Driver** 
- **4x DC Motors** (3-6V with gearbox)
- **Robot Car Chassis** with wheels
- **Battery**: 2S LiPo (7.4V) or 6x AA batteries
- **Jumper Wires**

### Optional Components
- **HC-SR04 Ultrasonic Sensor** - For auto obstacle avoidance
- **3x IR Sensors** - For line following mode
- **LED Indicators** - Status lights
- **Buzzer** - Audio feedback

**Total Cost**: ~$30-50 USD for complete setup

## 📋 Prerequisites

### For ESP32 Development
- [Arduino IDE](https://www.arduino.cc/en/software) 1.8.x or later
- ESP32 Board Support installed
- USB cable for programming

### For React Native App
- Node.js 16+ and npm
- Android phone with Android 6.0+
- Android SDK (for building)
- Expo CLI

## 🚀 Quick Start

### 1. Setup ESP32

```bash
# Clone or download this repository
cd esp32-car-controller

# Open esp32-car-controller.ino in Arduino IDE
# Configure board: Tools → Board → ESP32 Dev Module
# Select port: Tools → Port → [Your ESP32 Port]
# Upload the code
```

**Detailed instructions**: [ESP32 Setup Guide](esp32-car-controller/README.md)

### 2. Wire the Hardware

Follow the complete wiring guide: [Hardware Wiring Documentation](docs/hardware-wiring.md)

**Quick Reference**:
```
ESP32          L298N
GPIO 14   →    ENA (Motor A PWM)
GPIO 27   →    IN1 (Motor A Dir+)
GPIO 26   →    IN2 (Motor A Dir-)
GPIO 12   →    ENB (Motor B PWM)
GPIO 25   →    IN3 (Motor B Dir+)
GPIO 33   →    IN4 (Motor B Dir-)
VIN       →    +5V (from L298N)
GND       →    GND

Battery + →    L298N +12V
Battery - →    L298N GND
```

### 3. Setup React Native App

```bash
# Navigate to project directory
cd /home/manh/Desktop/remote-control-car

# Install dependencies
npm install

# Build and run on Android
npx expo prebuild
npx expo run:android
```

### 4. Connect and Drive!

1. Power on the ESP32 car
2. Open the app on your phone
3. Grant Bluetooth and Location permissions
4. Tap **"Conectar"** button
5. Select **"ESP32_CAR"** from the list
6. Start controlling! 🎮

## 📖 Documentation

### Getting Started
- [📘 ESP32 Setup Guide](esp32-car-controller/README.md) - Complete Arduino setup
- [🔌 Hardware Wiring Guide](docs/hardware-wiring.md) - Step-by-step assembly
- [🧪 Testing Guide](docs/testing-guide.md) - How to test your build

### Technical Documentation
- [📡 Protocol Specification](docs/protocol.md) - Bluetooth communication details
- [🔧 Troubleshooting Guide](docs/troubleshooting.md) - Common issues and solutions
- [⚙️ Configuration Guide](esp32-car-controller/config.h) - Pin and settings customization

## 🎮 How to Use

### Basic Controls

**Directional Movement** (Manual Mode):
- **⬆️ Forward** - Press and hold up arrow
- **⬇️ Backward** - Press and hold down arrow  
- **⬅️ Left** - Press and hold left arrow
- **➡️ Right** - Press and hold right arrow
- **Stop** - Release any button

**Speed Control**:
- **Baixa (Low)** - 30% speed
- **Média (Medium)** - 60% speed
- **Total (High)** - 100% speed

**Control Modes**:
- **Manual** - Direct control with buttons
- **Auto** - Autonomous obstacle avoidance (requires ultrasonic sensor)
- **Seguir Linha** - Follow black line (requires IR sensors)

### Commands Protocol

The app sends commands in format: `%COMMAND#`

| Command | Action | Description |
|---------|--------|-------------|
| `%F#` | Forward | Move forward |
| `%B#` | Backward | Move backward |
| `%L#` | Left | Turn left |
| `%R#` | Right | Turn right |
| `%S#` | Stop | Stop motors |
| `%1#` | Speed Low | Set 30% speed |
| `%2#` | Speed Med | Set 60% speed |
| `%3#` | Speed High | Set 100% speed |

See [Protocol Specification](docs/protocol.md) for details.

## 🏗️ Project Structure

```
remote-control-car/
├── app/                          # React Native app
│   ├── (home)/
│   │   └── index.tsx            # Main control screen
│   └── _layout.tsx              # App layout with providers
├── components/                   # React components
│   ├── Control.tsx              # Control interface with haptics
│   ├── Scan.tsx                 # Bluetooth device scanner
│   ├── ThemedButton.tsx         # Themed button component
│   ├── ThemedText.tsx           # Themed text component
│   └── ThemedView.tsx           # Themed view component
├── contexts/
│   └── BluetoothContext.tsx     # Bluetooth state management
├── constants/
│   ├── Colors.ts                # Color theme definitions
│   └── Commands.ts              # Command constants
├── esp32-car-controller/        # Arduino code for ESP32
│   ├── esp32-car-controller.ino # Main Arduino sketch
│   ├── config.h                 # Pin & configuration
│   ├── motor_control.h          # Motor control functions
│   ├── bluetooth_handler.h      # Bluetooth communication
│   └── README.md                # ESP32 setup guide
├── docs/                         # Documentation
│   ├── hardware-wiring.md       # Wiring diagrams
│   ├── protocol.md              # Communication protocol
│   ├── troubleshooting.md       # Common issues
│   └── testing-guide.md         # Testing procedures
├── package.json                 # Node dependencies
├── app.json                     # Expo configuration
└── README.md                    # This file
```

## 🔧 Configuration

### Customize ESP32 Settings

Edit `esp32-car-controller/config.h`:

```cpp
// Change Bluetooth device name
#define BT_DEVICE_NAME "MY_CAR"

// Adjust motor pins
#define ENA 14
#define IN1 27
// ...

// Adjust speed levels (0-255)
#define SPEED_LOW 100     // Increase for faster low speed
#define SPEED_MEDIUM 180  // Adjust as needed
#define SPEED_HIGH 255    // Maximum
```

### Customize App Settings

Edit `constants/Commands.ts` to modify command definitions, speed labels, etc.

## 🧪 Testing

Follow the comprehensive [Testing Guide](docs/testing-guide.md) to verify:

1. ✅ ESP32 code and Bluetooth connectivity
2. ✅ Motor and driver functionality  
3. ✅ Bluetooth command communication
4. ✅ React Native app connectivity
5. ✅ Real-world performance (range, latency, battery life)

**Quick Test**:
```bash
# Test ESP32 via Serial Monitor (115200 baud)
# Should see: "ESP32 Car Controller Starting..."

# Test commands via Serial Bluetooth Terminal app
# Send: %F# → Should move forward
# Send: %S# → Should stop
```

## 🐛 Troubleshooting

### Common Issues

**ESP32 not visible in Bluetooth scan**:
- Verify ESP32 model supports Bluetooth Classic (not just BLE)
- Check Serial Monitor shows "Bluetooth device started"
- Reset ESP32 (press EN button)

**Motors don't move**:
- Remove ENA/ENB jumpers on L298N
- Check battery voltage (should be 6-12V)
- Verify motor connections to L298N

**App won't connect**:
- Grant Bluetooth and Location permissions
- Pair device in phone's Bluetooth settings first
- Check ESP32 is powered on

See complete [Troubleshooting Guide](docs/troubleshooting.md) for more solutions.

## 📊 Performance

**Typical Performance Metrics**:
- **Bluetooth Range**: 10-15 meters line of sight
- **Control Latency**: 60-150ms average
- **Battery Life**: 
  - 6x AA batteries: 30-60 minutes
  - 2S LiPo 2000mAh: 45-90 minutes
- **Top Speed**: Depends on motors (typically 0.5-1.5 m/s)

## 🤝 Contributing

Contributions are welcome! Feel free to:

- 🐛 Report bugs
- 💡 Suggest new features
- 📝 Improve documentation
- 🔧 Submit pull requests

## 📝 License

This project is open source and available for educational and personal use.

## 🙏 Acknowledgments

- Built with [React Native](https://reactnative.dev/) and [Expo](https://expo.dev/)
- Bluetooth connectivity via [react-native-bluetooth-classic](https://github.com/kenjdavidson/react-native-bluetooth-classic)
- ESP32 Arduino core by [Espressif](https://github.com/espressif/arduino-esp32)

## 📞 Support

- **Issues**: Check [Troubleshooting Guide](docs/troubleshooting.md)
- **Documentation**: See [docs/](docs/) folder
- **Hardware Help**: [Hardware Wiring Guide](docs/hardware-wiring.md)

## 🗺️ Roadmap

Future enhancements:
- [ ] iOS support (requires MFi certification)
- [ ] Joystick control mode
- [ ] Telemetry data (battery level, distance, speed)
- [ ] Speed calibration for straight driving
- [ ] Recording and playback of movement patterns
- [ ] Multiple car support
- [ ] Web interface

## 📷 Demo Video

*[Add your demo video link here]*

---

**Built with ❤️ for robotics enthusiasts**

*Star ⭐ this repo if you found it helpful!*
