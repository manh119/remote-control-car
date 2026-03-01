# Quick Start Guide 🚀

Get your ESP32 car running in under 30 minutes!

## Prerequisites Checklist

Before starting, ensure you have:

- ✅ ESP32 board + USB cable
- ✅ L298N motor driver
- ✅ 4 DC motors + car chassis
- ✅ Battery (7-9V)
- ✅ Jumper wires (at least 8)
- ✅ Arduino IDE installed
- ✅ Android phone

## 5-Step Quick Setup

### Step 1: Upload ESP32 Code (5 min)

```bash
# Open Arduino IDE
# File → Open → esp32-car-controller/esp32-car-controller.ino

# Configure:
Tools → Board → ESP32 Dev Module
Tools → Port → [Your ESP32 Port]

# Click Upload button (→)
```

**Verify**: Serial Monitor shows "Bluetooth device started: ESP32_CAR"

### Step 2: Wire the Hardware (10 min)

**Minimum connections**:
```
ESP32    →    L298N
GPIO 14  →    ENA
GPIO 27  →    IN1
GPIO 26  →    IN2
GPIO 12  →    ENB
GPIO 25  →    IN3
GPIO 33  →    IN4
GND      →    GND
VIN      →    +5V

Motors   →    L298N
Left     →    OUT1, OUT2
Right    →    OUT3, OUT4

Battery+ →    L298N +12V
Battery- →    L298N GND
```

**Important**: Remove ENA/ENB jumpers on L298N!

### Step 3: Install App (5 min)

```bash
cd /home/manh/Desktop/remote-control-car

# Install dependencies
npm install
npx expo install expo-haptics

# Build and install on phone
npx expo run:android
```

### Step 4: Connect (2 min)

1. Power on the car
2. Open app on phone
3. Tap "Conectar"
4. Select "ESP32_CAR"
5. Wait for "Conectado!" status

### Step 5: Drive! (∞ min)

- Press ⬆️ to go forward
- Press ⬇️ to go backward
- Press ⬅️ to turn left
- Press ➡️ to turn right
- Release to stop

**Enjoy!** 🎮

## Troubleshooting Quick Fixes

| Problem | Quick Fix |
|---------|-----------|
| ESP32 not in Bluetooth | Press EN button to reset |
| Motors don't move | Check ENA/ENB jumpers removed |
| App won't connect | Grant Bluetooth + Location permissions |
| Code won't upload | Hold BOOT button during upload |
| Wrong direction | Swap motor +/- wires |

## Next Steps

- 📖 Read full [Installation Guide](docs/installation-guide.md)
- 🔧 See detailed [Hardware Wiring](docs/hardware-wiring.md)
- 🧪 Follow [Testing Guide](docs/testing-guide.md)
- 🐛 Check [Troubleshooting](docs/troubleshooting.md)

## Support

Need help? Check these in order:
1. [Troubleshooting Guide](docs/troubleshooting.md)
2. Serial Monitor (115200 baud)
3. [Installation Guide](docs/installation-guide.md)
4. [Hardware Wiring Guide](docs/hardware-wiring.md)

---

**Happy driving!** 🚗 For detailed instructions, see [README.md](README.md)
