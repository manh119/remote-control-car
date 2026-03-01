# Installation Guide

Complete step-by-step guide to set up your ESP32 Remote Control Car project.

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [ESP32 Setup](#esp32-setup)
3. [Hardware Assembly](#hardware-assembly)
4. [React Native App Setup](#react-native-app-setup)
5. [First Run](#first-run)
6. [Verification](#verification)

## Prerequisites

### Hardware
- ✅ ESP32 DevKit board
- ✅ L298N Motor Driver
- ✅ 4x DC Motors with gearbox
- ✅ Robot car chassis
- ✅ Battery (7.4V recommended)
- ✅ USB cable (for ESP32 programming)
- ✅ Jumper wires
- ✅ Android phone (Android 6.0+)

### Software

#### For ESP32 Development
- **Arduino IDE** 1.8.19 or later
  - Download from: https://www.arduino.cc/en/software
- **ESP32 Board Support**
  - Will be installed in Arduino IDE
- **USB to Serial drivers** (if needed)
  - CP210x or CH340 drivers

#### For React Native App Development
- **Node.js** 16.x or later
  - Download from: https://nodejs.org/
- **npm** (comes with Node.js)
- **Android Studio** (for Android SDK)
  - Or Expo Go app for quick testing
- **Git** (for version control)

## ESP32 Setup

### Step 1: Install Arduino IDE

1. Download Arduino IDE from https://www.arduino.cc/en/software
2. Install following the installer instructions
3. Open Arduino IDE

### Step 2: Add ESP32 Board Support

1. Open Arduino IDE
2. Go to `File` → `Preferences`
3. In "Additional Board Manager URLs", add:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Click `OK`
5. Go to `Tools` → `Board` → `Boards Manager`
6. Search for "esp32"
7. Install "esp32 by Espressif Systems" (version 2.0.x or later)
8. Wait for installation to complete

### Step 3: Upload Code to ESP32

1. **Connect ESP32** to computer via USB cable

2. **Open the sketch**:
   - Navigate to: `/home/manh/Desktop/remote-control-car/esp32-car-controller/`
   - Open `esp32-car-controller.ino`

3. **Configure Arduino IDE**:
   - `Tools` → `Board` → `ESP32 Arduino` → `ESP32 Dev Module`
   - `Tools` → `Port` → Select your ESP32 port
     - Linux: Usually `/dev/ttyUSB0` or `/dev/ttyACM0`
     - Windows: `COM3`, `COM4`, etc.
     - Mac: `/dev/cu.usbserial-*`
   - `Tools` → `Upload Speed` → `115200`
   - `Tools` → `Flash Frequency` → `80MHz`
   - `Tools` → `Partition Scheme` → `Default 4MB with spiffs`

4. **Upload code**:
   - Click the **Upload** button (→ icon)
   - Wait for "Done uploading" message
   - If upload fails, hold BOOT button on ESP32 while uploading

5. **Verify upload**:
   - Open Serial Monitor: `Tools` → `Serial Monitor`
   - Set baud rate to `115200`
   - Press EN button on ESP32
   - You should see:
     ```
     ESP32 Car Controller Starting...
     Motors initialized
     Bluetooth device started: ESP32_CAR
     Ready to receive commands.
     ```

### Step 4: Test Bluetooth

1. On your Android phone, go to `Settings` → `Bluetooth`
2. Look for "ESP32_CAR" in available devices
3. Pair with the device (no PIN or PIN: 1234)
4. If paired successfully, ESP32 is working! ✅

## Hardware Assembly

### Step 1: Prepare Components

Lay out all components:
- ESP32 board
- L298N motor driver
- 4 DC motors
- Car chassis
- Battery holder
- Jumper wires

### Step 2: Mount Components on Chassis

1. **Install motors** in chassis motor mounts
2. **Attach wheels** to motor shafts
3. **Mount L298N** on top of chassis with screws or tape
4. **Place ESP32** near L298N
5. **Mount battery holder** underneath or at rear

### Step 3: Connect Motors to L298N

**For 4WD Setup**:
```
Left Side Motors (parallel):
  Front Left (+) & Rear Left (+)  → L298N OUT1
  Front Left (-) & Rear Left (-)  → L298N OUT2

Right Side Motors (parallel):
  Front Right (+) & Rear Right (+) → L298N OUT3
  Front Right (-) & Rear Right (-) → L298N OUT4
```

**For 2WD Setup**:
```
Left Motor:  OUT1 (+), OUT2 (-)
Right Motor: OUT3 (+), OUT4 (-)
```

### Step 4: Connect ESP32 to L298N

Use jumper wires (Female-to-Male or Female-to-Female):

```
ESP32 Pin    →    L298N Pin
─────────────────────────────
GPIO 14      →    ENA
GPIO 27      →    IN1
GPIO 26      →    IN2
GPIO 12      →    ENB
GPIO 25      →    IN3
GPIO 33      →    IN4
GND          →    GND
VIN          →    +5V (output from L298N)
```

**Important**: Remove ENA and ENB jumpers from L298N board (if present)

### Step 5: Connect Power

```
Battery Positive (+) → L298N +12V terminal
Battery Negative (-) → L298N GND terminal
```

**⚠️ Safety**:
- Double-check polarity before connecting
- Use a switch between battery and L298N
- Never exceed 12V input on L298N

### Step 6: Cable Management

- Secure wires with zip ties
- Keep motor wires away from signal wires
- Ensure wires won't interfere with wheels
- Leave slack for movement

**Verification**: See [Hardware Wiring Guide](hardware-wiring.md) for detailed diagrams

## React Native App Setup

### Step 1: Install Dependencies

```bash
# Navigate to project directory
cd /home/manh/Desktop/remote-control-car

# Install Node.js dependencies
npm install

# Install expo-haptics (if not already installed)
npx expo install expo-haptics
```

### Step 2: Verify Dependencies

Check that these key packages are installed:
- `expo-haptics` - For haptic feedback
- `react-native-bluetooth-classic` - For Bluetooth communication
- `expo-router` - For navigation

### Step 3: Configure for Android

```bash
# Generate native Android code
npx expo prebuild

# This creates android/ and ios/ directories
```

### Step 4: Build and Install App

**Option A: Development Build (Recommended for testing)**
```bash
# Connect Android phone via USB
# Enable USB Debugging on phone

# Build and run
npx expo run:android

# App will install and launch automatically
```

**Option B: Using Expo Go (Quick testing, limited Bluetooth support)**
```bash
# Start Expo server
npx expo start

# Scan QR code with Expo Go app
# Note: Bluetooth Classic may not work in Expo Go
```

**Option C: Production Build (For final APK)**
```bash
# Install EAS CLI
npm install -g eas-cli

# Login to Expo account
eas login

# Build production APK
eas build --platform android --profile production

# Download and install APK on phone
```

### Step 5: Grant Permissions

When you first open the app:
1. Grant **Bluetooth** permission
2. Grant **Location** permission (required for Bluetooth scanning on Android)
3. If permissions are denied, go to phone Settings → Apps → [App Name] → Permissions

## First Run

### Step 1: Power On

1. Insert batteries into battery holder
2. Turn on power switch (if installed)
3. ESP32 LED should light up
4. Wait 2-3 seconds for Bluetooth to initialize

### Step 2: Open App

1. Launch the app on your Android phone
2. You should see the home screen with:
   - "Conectar" and "Desconectar" buttons at top
   - Status: "Não conectado!" (Not connected) in red

### Step 3: Connect to Car

1. Tap **"Conectar"** button
2. You'll see a list of paired Bluetooth devices
3. Tap **"ESP32_CAR"** from the list
4. Wait for connection (2-5 seconds)
5. Status should change to **"Conectado!"** (Connected) in green
6. Control interface will appear

### Step 4: Test Controls

1. **Set Speed**: Tap "Média" (Medium speed)
2. **Test Forward**: Press and hold ⬆️ button
   - Car should move forward
   - Release button, car should stop
3. **Test Backward**: Press and hold ⬇️ button
4. **Test Left**: Press and hold ⬅️ button
5. **Test Right**: Press and hold ➡️ button

### Step 5: Test Speed Levels

1. Tap **"Baixa"** (Low) - Car moves slowly
2. Tap **"Média"** (Medium) - Car moves medium speed
3. Tap **"Total"** (High) - Car moves fast

### Step 6: Test Haptic Feedback

- You should feel vibration when:
  - Pressing directional buttons (medium vibration)
  - Releasing buttons (light vibration)
  - Changing speed (medium vibration)
  - Changing modes (notification vibration)

## Verification

### Checklist

Complete this checklist to ensure everything is working:

**Hardware**:
- ☐ ESP32 powers on (LED lights up)
- ☐ Motors are properly connected
- ☐ Battery provides adequate voltage (6-12V)
- ☐ All wires are secure

**Bluetooth**:
- ☐ "ESP32_CAR" appears in Bluetooth scan
- ☐ Can pair with ESP32
- ☐ App connects successfully
- ☐ Connection is stable

**Controls**:
- ☐ Forward button makes car move forward
- ☐ Backward button makes car move backward
- ☐ Left button makes car turn left
- ☐ Right button makes car turn right
- ☐ Motors stop when releasing buttons
- ☐ All 3 speed levels work

**App Features**:
- ☐ Haptic feedback works
- ☐ Buttons highlight when pressed
- ☐ Connection status displays correctly
- ☐ Mode switching works (Manual/Auto/Line)

**Performance**:
- ☐ Control latency is acceptable (<200ms)
- ☐ Bluetooth range is adequate (10m+)
- ☐ Battery life is reasonable (30min+)

## Troubleshooting Installation

### ESP32 Code Won't Upload

**Error: "Failed to connect to ESP32"**
```
Solution:
1. Hold BOOT button while clicking Upload
2. Release after "Connecting..." appears
3. Try different USB cable (must be data cable)
4. Install CP210x or CH340 USB drivers
```

**Error: "Sketch too large"**
```
Solution:
Tools → Partition Scheme → "Default 4MB with spiffs"
```

### App Won't Build

**Error: "Metro bundler failed"**
```bash
# Clear cache and reinstall
rm -rf node_modules
npm install
npx expo start --clear
```

**Error: "Android SDK not found"**
```
Solution:
1. Install Android Studio
2. Open Android Studio → Settings → Android SDK
3. Install SDK Platform 33 or higher
4. Set ANDROID_HOME environment variable
```

### Hardware Issues

**Motors don't move**:
1. Check battery is connected and charged
2. Verify ENA/ENB jumpers removed from L298N
3. Confirm motor wiring to OUT1-4
4. Test motors directly with battery

**ESP32 won't power on**:
1. Check VIN connected to L298N +5V
2. Verify GND connection
3. Try powering ESP32 via USB separately

### Bluetooth Issues

**Can't find "ESP32_CAR"**:
1. Check Serial Monitor shows "Bluetooth device started"
2. Reset ESP32 (press EN button)
3. Verify ESP32 model supports Bluetooth Classic
4. Try on different Android phone

**App won't connect**:
1. Grant all permissions in app settings
2. Pair device in phone's Bluetooth settings first
3. Close and restart app
4. Reset ESP32

## Next Steps

After successful installation:

1. ✅ **Read the full [Testing Guide](testing-guide.md)** for comprehensive testing
2. ✅ **Review [Troubleshooting Guide](troubleshooting.md)** for common issues
3. ✅ **Customize settings** in `esp32-car-controller/config.h`
4. ✅ **Calibrate motor speeds** if car doesn't drive straight
5. ✅ **Add optional features** (ultrasonic sensor, LEDs, buzzer)
6. ✅ **Build an enclosure** to protect electronics

## Support Resources

- **Hardware Wiring**: [hardware-wiring.md](hardware-wiring.md)
- **Protocol Details**: [protocol.md](protocol.md)
- **Troubleshooting**: [troubleshooting.md](troubleshooting.md)
- **Testing Procedures**: [testing-guide.md](testing-guide.md)

## Video Tutorials

*[Add video tutorial links here if available]*

---

**Installation complete!** 🎉 You're now ready to control your ESP32 car. Have fun! 🚗

If you encounter any issues, check the [Troubleshooting Guide](troubleshooting.md) or the detailed [Testing Guide](testing-guide.md).
