# Testing Guide - ESP32 Car Controller

Complete guide for testing the Bluetooth-controlled car system.

## Pre-Testing Checklist

Before you begin testing, ensure you have:

- ☐ ESP32 with uploaded code
- ☐ L298N motor driver properly wired
- ☐ Motors connected to L298N
- ☐ Battery connected and charged (7-12V)
- ☐ Android phone with the app installed
- ☐ USB cable for monitoring (optional)

## Testing Phases

### Phase 1: ESP32 Code Verification

**Goal**: Verify ESP32 code uploaded successfully and Bluetooth is working.

#### 1.1 Serial Monitor Test

1. Connect ESP32 to computer via USB
2. Open Arduino IDE → Tools → Serial Monitor (115200 baud)
3. Press EN button on ESP32 to reset

**Expected Output:**
```
ESP32 Car Controller Starting...
Motors initialized
Bluetooth device started: ESP32_CAR
Ready to receive commands.
Setup complete! Ready to receive commands.
```

**If you see this**: ✅ ESP32 code is working correctly

**If you don't see this**:
- Check baud rate is set to 115200
- Verify code was uploaded successfully
- Try re-uploading the code
- Check board selection: Tools → Board → ESP32 Dev Module

#### 1.2 Bluetooth Visibility Test

1. On Android phone, go to Settings → Bluetooth
2. Look for "ESP32_CAR" in available devices
3. Try pairing (may require PIN: 1234 or no PIN)

**Expected Result**: ✅ "ESP32_CAR" appears and pairs successfully

**If device doesn't appear**:
- Check Serial Monitor shows "Bluetooth device started"
- Reset ESP32 (press EN button)
- Verify your ESP32 model supports Bluetooth Classic
- Check [Troubleshooting Guide](troubleshooting.md#cant-find-esp32_car-device)

### Phase 2: Motor Hardware Test

**Goal**: Verify motors and motor driver are working.

#### 2.1 Direct Motor Test (Without Bluetooth)

Temporarily modify `esp32-car-controller.ino`:

```cpp
void loop() {
  // Test forward movement
  Serial.println("Testing FORWARD");
  moveForward();
  delay(2000);
  
  stopMotors();
  delay(1000);
  
  // Test backward movement
  Serial.println("Testing BACKWARD");
  moveBackward();
  delay(2000);
  
  stopMotors();
  delay(1000);
  
  // Test left turn
  Serial.println("Testing LEFT");
  turnLeft();
  delay(1000);
  
  stopMotors();
  delay(1000);
  
  // Test right turn
  Serial.println("Testing RIGHT");
  turnRight();
  delay(1000);
  
  stopMotors();
  delay(5000); // Long pause before repeating
}
```

Upload this modified code and observe:

**Expected Behavior:**
- ✅ Car moves forward for 2 seconds
- ✅ Stops for 1 second
- ✅ Moves backward for 2 seconds
- ✅ Stops for 1 second
- ✅ Turns left for 1 second
- ✅ Stops for 1 second
- ✅ Turns right for 1 second
- ✅ Repeats cycle

**If motors don't move**:
- Check ENA/ENB jumpers are removed on L298N
- Verify battery is connected and charged
- Check motor wiring to L298N OUT1-4
- See [Motor Troubleshooting](troubleshooting.md#motors-dont-run-at-all)

**If motors run in wrong direction**:
- Swap motor polarity (+ and - wires)
- Or modify code (swap HIGH/LOW in motor_control.h)

**After successful test**: Re-upload original code with Bluetooth control!

#### 2.2 Speed Level Test

Add to `loop()` temporarily:

```cpp
void loop() {
  // Test speed levels
  setMotorSpeed(SPEED_LOW);
  Serial.println("Speed: LOW");
  moveForward();
  delay(3000);
  
  setMotorSpeed(SPEED_MEDIUM);
  Serial.println("Speed: MEDIUM");
  moveForward();
  delay(3000);
  
  setMotorSpeed(SPEED_HIGH);
  Serial.println("Speed: HIGH");
  moveForward();
  delay(3000);
  
  stopMotors();
  delay(5000);
}
```

**Expected Behavior:**
- ✅ Car moves slowly for 3 seconds
- ✅ Car moves medium speed for 3 seconds
- ✅ Car moves fast for 3 seconds
- ✅ Noticeable difference between speeds

### Phase 3: Bluetooth Command Test

**Goal**: Test Bluetooth communication without the app.

#### 3.1 Serial Bluetooth Terminal Test

1. **Install App**: Download "Serial Bluetooth Terminal" from Google Play
2. **Connect**: 
   - Open app
   - Menu → Devices → Select "ESP32_CAR"
   - Connect
3. **Send Commands**: Type and send each command:

| Command | Expected Action | Expected Serial Output |
|---------|----------------|----------------------|
| `%3#` | Set high speed | "Speed set to: 255" |
| `%F#` | Move forward | "Moving Forward" |
| `%S#` | Stop | "Motors Stopped" |
| `%B#` | Move backward | "Moving Backward" |
| `%S#` | Stop | "Motors Stopped" |
| `%L#` | Turn left | "Turning Left" |
| `%S#` | Stop | "Motors Stopped" |
| `%R#` | Turn right | "Turning Right" |
| `%S#` | Stop | "Motors Stopped" |
| `%2#` | Medium speed | "Speed set to: 153" |
| `%1#` | Low speed | "Speed set to: 77" |

**Expected Results:**
- ✅ Each command triggers correct action
- ✅ Serial Monitor shows command processing
- ✅ App receives "OK" response (if configured)

**If commands don't work**:
- Verify exact format: `%COMMAND#` (no spaces)
- Check Serial Monitor for "Unknown command"
- See [Bluetooth Troubleshooting](troubleshooting.md#can-pair-but-cant-send-commands)

#### 3.2 Invalid Command Test

Send invalid commands to test error handling:

| Command | Expected Result |
|---------|----------------|
| `F#` | No action (missing %) |
| `%F` | No action (missing #) |
| `%X#` | "ERR" response (unknown command) |

**Expected**: ✅ Car ignores invalid commands and doesn't crash

### Phase 4: React Native App Test

**Goal**: Test the complete system with the mobile app.

#### 4.1 App Installation

```bash
cd /home/manh/Desktop/remote-control-car
npm install
npx expo prebuild
npx expo run:android
```

**Expected**: ✅ App installs and opens on phone

**Common Issues**:
- "Metro bundler failed": Run `npm install` again
- "Build failed": Check Android SDK is installed
- "Permission denied": Enable USB debugging on phone

#### 4.2 Connection Test

1. Open the app
2. Grant Bluetooth and Location permissions if prompted
3. Tap "Conectar" button
4. Select "ESP32_CAR" from list

**Expected**:
- ✅ Status changes to "Conectado!" (green text)
- ✅ Control buttons appear
- ✅ No error messages

**If connection fails**:
- Ensure ESP32 is powered on
- Check Bluetooth is enabled on phone
- Try forgetting device and re-pairing
- Check app permissions in phone settings

#### 4.3 Control Interface Test

Test each control:

**Directional Controls** (hold and release):

| Button | Expected Action | Notes |
|--------|----------------|-------|
| ⬆️ Up | Car moves forward while held | Should stop when released |
| ⬇️ Down | Car moves backward while held | Should stop when released |
| ⬅️ Left | Car turns left while held | Should stop when released |
| ➡️ Right | Car turns right while held | Should stop when released |

**Speed Controls** (tap to change):

| Button | Expected Action | Visual Feedback |
|--------|----------------|-----------------|
| Baixa | Speed set to 30% | Button turns blue |
| Média | Speed set to 60% | Button turns blue |
| Total | Speed set to 100% | Button turns pink |

**Mode Controls** (tap to switch):

| Button | Expected Action | Description |
|--------|----------------|-------------|
| Manual | Enter manual mode | Directional controls active |
| Auto | Enter auto mode | Car avoids obstacles (if sensor present) |
| Seguir Linha | Line follow mode | Car follows black line (if sensors present) |

**Expected Haptic Feedback**:
- ✅ Medium vibration when pressing directional buttons
- ✅ Light vibration when releasing directional buttons
- ✅ Vibration when changing speed
- ✅ Notification vibration when changing modes

#### 4.4 Visual Feedback Test

**Expected Visual Changes**:
- ✅ Directional arrows change color when pressed (blue tint)
- ✅ Speed buttons highlight when selected
- ✅ Speed percentage shown in text

**If haptics don't work**:
- Check phone haptic settings are enabled
- Some phones don't support haptic feedback
- Feature is optional, car will still work

### Phase 5: Real-World Testing

**Goal**: Test in actual usage scenarios.

#### 5.1 Range Test

1. Place car on flat surface
2. Move forward 2 meters
3. Continue moving phone away while controlling

**Expected Range**: 
- Typical: 10-15 meters line of sight
- With obstacles: 5-10 meters

**Measure at what distance**:
- Connection becomes unstable
- Commands have noticeable delay
- Connection drops

#### 5.2 Latency Test

1. Press forward button
2. Measure time until car starts moving
3. Release button
4. Measure time until car stops

**Expected Latency**:
- Start: 60-150ms
- Stop: 60-150ms
- Total: ~100ms average

**If latency > 500ms**:
- Check Bluetooth interference
- Reduce distance
- Check battery voltage

#### 5.3 Battery Life Test

1. Fully charge battery
2. Run car continuously
3. Measure time until noticeably slow

**Expected Battery Life**:
- 6x AA batteries: 30-60 minutes
- 2S LiPo 2000mAh: 45-90 minutes
- Depends on usage (high speed drains faster)

#### 5.4 Stress Test

1. Rapid button presses (5-10 per second)
2. Quickly switch modes
3. Change speed while moving

**Expected Behavior**:
- ✅ Car responds to all commands
- ✅ No crashes or freezes
- ✅ Commands queue properly
- ✅ No overheating

**If ESP32 resets**:
- Add capacitor for power stability
- Reduce command frequency
- Check power supply

### Phase 6: Optional Features Test

#### 6.1 Auto Mode Test (if ultrasonic sensor installed)

1. Switch to "Auto" mode
2. Place car in open area
3. Place obstacle in front of car
4. Observe autonomous behavior

**Expected Behavior**:
- ✅ Car moves forward
- ✅ Detects obstacle at ~20cm
- ✅ Stops and reverses
- ✅ Turns to avoid obstacle
- ✅ Continues moving

#### 6.2 Line Follow Test (if IR sensors installed)

1. Create black line track (electrical tape on white surface)
2. Switch to "Seguir Linha" mode
3. Place car on line
4. Observe line following

**Expected Behavior**:
- ✅ Car follows black line
- ✅ Corrects when drifting off line
- ✅ Handles curves smoothly

## Testing Checklist

After completing all tests, verify:

- ☐ ESP32 code uploads and runs correctly
- ☐ Bluetooth connects reliably
- ☐ All 4 directions work correctly
- ☐ All 3 speed levels work
- ☐ Motors stop when buttons released
- ☐ App connects without errors
- ☐ Haptic feedback works
- ☐ Visual feedback works
- ☐ Car responds within reasonable latency
- ☐ Battery life is acceptable
- ☐ No overheating issues
- ☐ Connection is stable at 10m range
- ☐ All safety features work (stop on disconnect)
- ☐ Optional modes work (if sensors installed)

## Performance Benchmarks

Record your test results:

```
Date: _______________

Hardware Configuration:
- ESP32 Model: _______________
- Motor Driver: _______________
- Battery Type: _______________
- Battery Voltage: _______V

Performance Metrics:
- Connection Time: _______ms
- Average Latency: _______ms
- Bluetooth Range: _______m
- Battery Life: _______minutes
- Top Speed: _______m/s

Issues Encountered:
1. _______________
2. _______________
3. _______________

Notes:
___________________________________
___________________________________
___________________________________
```

## Common Test Failures and Solutions

| Symptom | Likely Cause | Solution |
|---------|-------------|----------|
| Car doesn't move | Motor/driver issue | See Phase 2.1 |
| No Bluetooth device | Code not running | See Phase 1.1 |
| Can't connect | Permission issue | Grant app permissions |
| High latency | Interference | Reduce distance, remove obstacles |
| Inconsistent movement | Low battery | Charge/replace battery |
| ESP32 resets | Power issue | Add capacitor, check voltage |
| Motors run wrong way | Polarity issue | Swap wires or modify code |

## Advanced Testing

### Protocol Analyzer

Log all commands for analysis:

```cpp
void processCommand(char cmd) {
  unsigned long timestamp = millis();
  Serial.print(timestamp);
  Serial.print(" ms - Command: ");
  Serial.println(cmd);
  
  // Process command...
}
```

### Latency Measurement

Add to app code:

```typescript
const sendCommandWithLatency = async (command: string) => {
  const startTime = Date.now();
  await sendCommand(command);
  const latency = Date.now() - startTime;
  console.log(`Latency: ${latency}ms`);
};
```

### Network Traffic Monitor

Use Bluetooth sniffer to analyze:
- Command frequency
- Packet size
- Retry attempts
- Error rate

## Continuous Testing

After initial testing, perform regular checks:

**Weekly**:
- Test all basic movements
- Check battery voltage
- Inspect wire connections

**Monthly**:
- Full system test
- Update test benchmarks
- Check for wear on components

## Test Reports

Document issues for troubleshooting:

**Issue Template**:
```
Title: [Brief description]
Date: [Date]
Phase: [Which test phase]

Description:
[Detailed description of issue]

Steps to Reproduce:
1. [Step 1]
2. [Step 2]
3. [Step 3]

Expected Result:
[What should happen]

Actual Result:
[What actually happened]

Environment:
- ESP32 Model: [Model]
- Battery Voltage: [Voltage]
- Phone Model: [Model]
- Distance: [Meters]

Logs:
[Serial Monitor output or app logs]

Solution:
[How it was fixed]
```

## Next Steps After Testing

Once all tests pass:

1. ✅ **Document any modifications** made during testing
2. ✅ **Calibrate** motor speeds if car doesn't drive straight
3. ✅ **Optimize** code based on performance measurements
4. ✅ **Add features** like telemetry, battery monitoring
5. ✅ **Build enclosure** to protect electronics
6. ✅ **Share your project** with the community!

## Resources

- [Troubleshooting Guide](troubleshooting.md)
- [Hardware Wiring Guide](hardware-wiring.md)
- [Protocol Specification](protocol.md)
- [ESP32 Arduino Core Docs](https://docs.espressif.com/projects/arduino-esp32/)

---

**Happy Testing!** 🚗 If you encounter issues not covered here, check the [troubleshooting guide](troubleshooting.md) or open an issue on GitHub.
