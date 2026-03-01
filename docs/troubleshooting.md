# Troubleshooting Guide

Common issues and solutions for ESP32 Car Controller project.

## Table of Contents

- [Hardware Issues](#hardware-issues)
- [Bluetooth Issues](#bluetooth-issues)
- [Motor Issues](#motor-issues)
- [Power Issues](#power-issues)
- [Software Issues](#software-issues)
- [App Issues](#app-issues)

## Hardware Issues

### ESP32 Won't Power On

**Symptoms:**
- No LED lights on ESP32
- No Bluetooth device appears
- Serial Monitor shows nothing

**Solutions:**

1. **Check USB cable**: Try a different cable (data cable, not just charging)
2. **Check battery voltage**: Must be 6-12V
3. **Verify L298N +5V output**:
   ```
   Use multimeter: Should read ~5V between L298N +5V and GND
   ```
4. **Check VIN connection**: ESP32 VIN must connect to L298N +5V
5. **Try USB power**: Connect ESP32 via USB directly to rule out power issues

### L298N Gets Very Hot

**Symptoms:**
- L298N heatsink is hot to touch
- Motors run slow or stop
- Burning smell

**Solutions:**

1. **Check motor current draw**: L298N max is 2A per channel
   - Solution: Use smaller motors or add heatsink fan
2. **Verify voltage**: Don't exceed 12V input
3. **Check for short circuits**: Disconnect motors, test again
4. **Add cooling**: Mount small fan or larger heatsink
5. **Reduce duty cycle**: Lower speed settings or add breaks

### Loose Connections

**Symptoms:**
- Intermittent operation
- Random disconnections
- Motors stop randomly

**Solutions:**

1. **Solder connections**: Better than jumper wires for permanent setup
2. **Use terminal blocks**: Screw terminals for motor wires
3. **Strain relief**: Secure wires with zip ties or hot glue
4. **Check breadboard**: If using breadboard, connections may be loose
5. **Inspect for broken wires**: Test continuity with multimeter

## Bluetooth Issues

### Can't Find "ESP32_CAR" Device

**Symptoms:**
- ESP32 powered on but not visible in Bluetooth scan
- Serial Monitor shows no Bluetooth messages

**Solutions:**

1. **Check Serial Monitor output**:
   ```
   Should see:
   "ESP32 Car Controller Starting..."
   "Motors initialized"
   "Bluetooth device started: ESP32_CAR"
   ```

2. **Verify ESP32 model**: Not all ESP32 boards have Bluetooth
   - ✅ ESP32-WROOM-32 (has BT)
   - ✅ ESP32 DevKit V1 (has BT)
   - ❌ ESP32-S2 (no Bluetooth Classic)
   - ❌ ESP32-C3 (only BLE, not Classic)

3. **Reset ESP32**: Press EN button

4. **Re-upload code**: Bluetooth may not initialize properly
   ```bash
   Tools → Erase Flash: "All Flash Contents"
   Then re-upload sketch
   ```

5. **Check Android version**: Bluetooth Classic may have issues on Android 12+
   - Ensure all permissions granted in app settings

6. **Try different device**: Test with another phone/tablet

### Bluetooth Connects Then Immediately Disconnects

**Symptoms:**
- Device appears, connects briefly, then disconnects
- App shows "Connected" then immediately "Disconnected"

**Solutions:**

1. **Check power supply**: ESP32 + Bluetooth draws more current
   - Solution: Use battery, not just USB power
   - USB power may not provide enough current

2. **Remove other Bluetooth connections**: 
   - Unpair from other devices
   - Forget device and re-pair

3. **Check for code errors**:
   ```cpp
   // Make sure this is in setup():
   SerialBT.begin(BT_DEVICE_NAME);
   ```

4. **Increase Bluetooth power**:
   ```cpp
   // Add to setup():
   esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
   esp_bt_controller_init(&bt_cfg);
   ```

5. **Check Serial Monitor for errors**: Look for stack traces or error messages

### Can Pair But Can't Send Commands

**Symptoms:**
- Bluetooth connected successfully
- Commands sent but car doesn't respond
- No "OK" response received

**Solutions:**

1. **Verify protocol format**:
   ```
   Correct:   %F#   %B#   %1#
   Wrong:     F#    %F    F
   ```

2. **Check Serial Monitor**: Should show "Processing command: X"

3. **Test with Serial Bluetooth Terminal**:
   - Install app from Play Store
   - Connect to ESP32_CAR
   - Manually type: `%F#` and press send

4. **Verify Bluetooth mode**: Must use SPP (Serial Port Profile), not BLE

5. **Check buffer size**: Commands might be too long
   ```cpp
   // In config.h, ensure:
   #define CMD_BUFFER_SIZE 10
   ```

## Motor Issues

### Motors Don't Run At All

**Symptoms:**
- ESP32 powered on, Bluetooth connected
- Commands sent but no motor movement
- No sound from motors

**Solutions:**

1. **Check ENA/ENB jumpers**: Must be removed if using PWM control
   ```
   L298N board has blue jumpers on ENA and ENB
   → Remove them when using PWM from ESP32
   ```

2. **Test motors directly**:
   ```
   Disconnect from L298N
   Connect motor directly to battery (briefly!)
   If motor doesn't run → motor is broken
   ```

3. **Verify connections**:
   ```bash
   # Check with multimeter:
   ESP32 GPIO 14 → L298N ENA pin
   ESP32 GPIO 27 → L298N IN1 pin
   etc.
   ```

4. **Check battery voltage**: Must be sufficient for motors
   ```
   Use multimeter on L298N +12V terminal
   Should read 6-12V
   ```

5. **Verify code uploaded**: Open Serial Monitor, send `%F#`
   ```
   Should see: "Processing command: F"
             "Moving Forward"
   ```

6. **Test IN pins manually**:
   ```cpp
   void loop() {
     digitalWrite(IN1, HIGH);
     digitalWrite(IN2, LOW);
     digitalWrite(IN3, HIGH);
     digitalWrite(IN4, LOW);
     ledcWrite(PWM_CHANNEL_A, 255);
     ledcWrite(PWM_CHANNEL_B, 255);
     delay(2000);
   }
   ```

### Motors Run in Wrong Direction

**Symptoms:**
- Forward command makes car go backward
- Left command turns right
- Motors spin opposite direction

**Solutions:**

1. **Swap motor polarity**: Switch + and - wires on problematic motor
   ```
   OUT1 and OUT2 on L298N
   Swap which wire goes to which terminal
   ```

2. **Swap IN pins in code**:
   ```cpp
   // For Motor A, in motor_control.h:
   void moveForward() {
     digitalWrite(IN1, LOW);   // Swapped
     digitalWrite(IN2, HIGH);  // Swapped
     // ...
   }
   ```

3. **Check motor groups**: Ensure left motors are on Motor A, right motors on Motor B

### One Side Motors Don't Work

**Symptoms:**
- Right motors work, left motors don't (or vice versa)
- Car only spins in place

**Solutions:**

1. **Check that side's connections**:
   ```
   For Motor A (left):
   - ESP32 GPIO 14 → L298N ENA
   - ESP32 GPIO 27 → L298N IN1
   - ESP32 GPIO 26 → L298N IN2
   - OUT1 and OUT2 → Left motors
   ```

2. **Test with code**:
   ```cpp
   // Test Motor A only:
   digitalWrite(IN1, HIGH);
   digitalWrite(IN2, LOW);
   ledcWrite(PWM_CHANNEL_A, 255);
   ```

3. **Check L298N**: One channel might be damaged
   - Try connecting motor to the other channel
   - If works → L298N channel is bad

4. **Verify PWM**:
   ```cpp
   // Make sure PWM is set up for both channels:
   ledcSetup(PWM_CHANNEL_A, PWM_FREQ, PWM_RESOLUTION);
   ledcSetup(PWM_CHANNEL_B, PWM_FREQ, PWM_RESOLUTION);
   ```

### Motors Run But Very Slow

**Symptoms:**
- Motors make noise but barely turn
- Car moves very slowly even on high speed
- Motors struggle to move car

**Solutions:**

1. **Check battery level**: Weak battery = slow motors
   ```
   Measure voltage: Should be 7-9V
   Below 6V → replace/recharge battery
   ```

2. **Increase PWM values**:
   ```cpp
   // In config.h:
   #define SPEED_LOW 128      // Was 77
   #define SPEED_MEDIUM 200   // Was 153
   #define SPEED_HIGH 255     // Already max
   ```

3. **Check for mechanical issues**:
   - Wheels rubbing on chassis
   - Gears not meshing properly
   - Something stuck in wheels

4. **Verify voltage reaching motors**:
   ```
   Use multimeter on L298N OUT1/OUT2 while running
   Should read close to battery voltage
   ```

5. **Check motor current draw**: Motors might need more current than L298N provides
   - L298N max: 2A per channel
   - Solution: Use different motor driver (BTS7960, TB6612)

### Car Doesn't Drive Straight

**Symptoms:**
- Forward command makes car veer left or right
- Need to constantly correct direction

**Solutions:**

1. **Normal for cheap DC motors**: They have different speeds
   
2. **Software compensation**:
   ```cpp
   // In motor_control.h, adjust PWM values:
   void moveForward() {
     digitalWrite(IN1, HIGH);
     digitalWrite(IN2, LOW);
     digitalWrite(IN3, HIGH);
     digitalWrite(IN4, LOW);
     ledcWrite(PWM_CHANNEL_A, currentSpeed);      // Left motor
     ledcWrite(PWM_CHANNEL_B, currentSpeed * 0.9); // Right motor slower
   }
   ```

3. **Calibrate each motor**: Measure actual RPM, adjust PWM accordingly

4. **Use encoders**: For precise speed control (advanced)

5. **Check mechanical**: Ensure all wheels same size, properly aligned

## Power Issues

### ESP32 Resets Randomly

**Symptoms:**
- ESP32 reboots during operation
- Bluetooth disconnects randomly
- Serial Monitor shows "rst:0x8 (TG1WDT_SYS_RESET)"

**Solutions:**

1. **Insufficient current**: ESP32 + Bluetooth needs ~200-500mA
   ```
   Solution: Use dedicated power supply or better battery
   ```

2. **Voltage drops**: When motors start, voltage dips
   ```
   Solution: Add capacitor across power supply
   - 1000µF electrolytic capacitor
   - Connect between VIN and GND on ESP32
   ```

3. **Separate power supplies**:
   ```
   Option 1: Power ESP32 from USB, motors from battery
   Option 2: Use voltage regulator (LM7805) for ESP32
   ```

4. **Check for shorts**: Especially when motors are running

### Battery Drains Quickly

**Symptoms:**
- Fresh batteries only last 5-10 minutes
- Car slows down quickly
- Battery gets hot

**Solutions:**

1. **Check for short circuits**: Measure current draw
   ```
   Normal: 0.5-2A depending on motors
   High: >5A indicates problem
   ```

2. **Use higher capacity battery**:
   ```
   6x AA (2000mAh) → runtime: 30-60 minutes
   2S LiPo (3000mAh) → runtime: 1-2 hours
   ```

3. **Reduce motor usage**:
   - Use lower speed settings
   - Add breaks between movements

4. **Check motor efficiency**: Worn motors draw more current

5. **Add auto-shutoff**:
   ```cpp
   unsigned long lastActivityTime = millis();
   
   void loop() {
     if (millis() - lastActivityTime > 300000) { // 5 minutes
       stopMotors();
       SerialBT.println("Auto shutdown");
       esp_deep_sleep_start();
     }
   }
   ```

## Software Issues

### Code Won't Compile

**Common errors and solutions:**

1. **`BluetoothSerial.h` not found**:
   ```
   Error: BluetoothSerial.h: No such file or directory
   Solution: Install ESP32 board support in Arduino IDE
   ```

2. **`ledcSetup` not defined**:
   ```
   Solution: Select correct board: ESP32 Dev Module
   ```

3. **Multiple definition errors**:
   ```
   Solution: Use #ifndef guards in .h files (already included)
   ```

4. **Sketch too big**:
   ```
   Solution: Change partition scheme:
   Tools → Partition Scheme → Default 4MB with spiffs
   ```

### Code Won't Upload

**Symptoms:**
- "Failed to connect to ESP32" error
- "Timeout" errors during upload

**Solutions:**

1. **Hold BOOT button**: Press and hold while clicking Upload
   - Release when "Connecting..." appears

2. **Check USB cable**: Must be data cable, not charging cable

3. **Check COM port**: 
   ```
   Tools → Port → Select correct port
   Linux: /dev/ttyUSB0 or /dev/ttyACM0
   Windows: COM3, COM4, etc.
   Mac: /dev/cu.usbserial-*
   ```

4. **Install drivers**: ESP32 uses CP210x or CH340 USB chip
   - Download from manufacturer website

5. **Try lower upload speed**:
   ```
   Tools → Upload Speed → 115200
   ```

6. **Erase flash first**:
   ```
   Tools → Erase Flash → All Flash Contents
   ```

### Serial Monitor Shows Garbage

**Symptoms:**
- Random characters in Serial Monitor
- Unreadable text

**Solutions:**

1. **Check baud rate**: Must match code
   ```
   Serial Monitor: Set to 115200
   Code: Serial.begin(115200);
   ```

2. **Select line ending**: Set to "Both NL & CR"

3. **Press EN button**: Reset ESP32 after opening Serial Monitor

## App Issues

### App Won't Install

**Solutions:**

1. **Enable USB debugging** on Android phone
2. **Check Android version**: App requires Android 6.0+
3. **Rebuild app**:
   ```bash
   cd /home/manh/Desktop/remote-control-car
   rm -rf node_modules
   npm install
   npx expo prebuild --clean
   npx expo run:android
   ```

### App Crashes on Open

**Solutions:**

1. **Check permissions**: Bluetooth and Location required
2. **Grant manually**: Settings → Apps → App name → Permissions
3. **Check logs**:
   ```bash
   npx react-native log-android
   ```

### Buttons Don't Respond

**Solutions:**

1. **Must be connected first**: Connect to ESP32_CAR before using controls
2. **Check Bluetooth connection**: Status should show "Conectado!"
3. **Verify device variable**: `selectedDevice` must not be null

### High Latency / Delay

**Symptoms:**
- Commands take 1-2 seconds to execute
- Car responds slowly to button presses

**Solutions:**

1. **Reduce Bluetooth distance**: Keep phone within 5-10 meters
2. **Remove obstacles**: Walls reduce Bluetooth signal
3. **Check for interference**: Other Bluetooth devices, WiFi routers
4. **Reduce command frequency**: Don't spam commands
5. **Check battery**: Low voltage causes slow response

## General Debugging Tips

### Enable Verbose Logging

```cpp
// Add to setup():
Serial.begin(115200);
Serial.setDebugOutput(true);

// Add throughout code:
Serial.print("Variable value: ");
Serial.println(value);
```

### Use LED for Status

```cpp
// Blink pattern for different states:
// Fast blink: Waiting for Bluetooth
// Slow blink: Connected
// Solid: Receiving command
// Off: Error

void loop() {
  if (SerialBT.hasClient()) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, millis() % 1000 < 500); // Blink
  }
}
```

### Test Components Individually

1. **Test motors**: Bypass controller, connect direct to battery
2. **Test Bluetooth**: Send/receive test messages
3. **Test ESP32**: Run blink sketch first
4. **Test power**: Measure voltages at each point

### Common Mistake Checklist

- ☐ Battery connected and charged
- ☐ ESP32 and L298N share common ground
- ☐ ENA/ENB jumpers removed on L298N
- ☐ Correct board selected in Arduino IDE
- ☐ USB cable is data cable (not charging only)
- ☐ Baud rate matches (115200)
- ☐ Bluetooth permissions granted on phone
- ☐ Commands have correct format (`%X#`)
- ☐ Motor wires connected to correct terminals
- ☐ GPIO pins match between code and wiring

## Still Having Issues?

1. **Check Serial Monitor**: Most issues show error messages there
2. **Test with minimal code**: Strip down to basics, add features back
3. **Verify with multimeter**: Check all voltages and connections
4. **Ask for help**: Provide:
   - Error messages from Serial Monitor
   - Photos of wiring
   - Code modifications made
   - Steps already tried

## Additional Resources

- [ESP32 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [L298N Troubleshooting](https://lastminuteengineers.com/l298n-dc-stepper-driver-arduino-tutorial/)
- [React Native Bluetooth Classic Issues](https://github.com/kenjdavidson/react-native-bluetooth-classic/issues)

---

**Good luck with your project!** 🚗
