# Communication Protocol Specification

Complete specification for Bluetooth communication between React Native app and ESP32 car controller.

## Overview

The protocol uses a simple text-based format over Bluetooth Classic Serial (SPP - Serial Port Profile):

```
%<COMMAND>#
```

- **Start Delimiter**: `%`
- **Command**: Single character (A-Z, 0-9)
- **End Delimiter**: `#`

## Protocol Characteristics

- **Type**: Text-based, human-readable
- **Transport**: Bluetooth Classic (Serial Port Profile)
- **Encoding**: ASCII
- **Baud Rate**: 115200
- **Flow Control**: None
- **Parity**: None
- **Stop Bits**: 1

## Command Format

### Structure

```
┌─────┬──────────┬─────┐
│  %  │ COMMAND  │  #  │
└─────┴──────────┴─────┘
  1B      1B       1B
```

- Total length: 3 bytes per command
- Case-sensitive (uppercase recommended)
- No spaces or additional characters

### Examples

```
Valid:     %F#   %B#   %1#   %A#
Invalid:   F#    %F    F     % F #
```

## Command Reference

### Movement Commands

| Command | Full Syntax | Action | Description | Response |
|---------|-------------|--------|-------------|----------|
| F | `%F#` | Forward | Both motors move forward at current speed | `OK\n` |
| B | `%B#` | Backward | Both motors move backward at current speed | `OK\n` |
| L | `%L#` | Left | Left motors stop, right motors forward | `OK\n` |
| R | `%R#` | Right | Right motors stop, left motors forward | `OK\n` |
| S | `%S#` | Stop | All motors stop, switch to manual mode | `OK\n` |

**Notes:**
- Movement commands only work in **Manual Mode**
- In Auto or Line Follow mode, these commands are ignored
- Speed is determined by the last speed command sent

### Speed Commands

| Command | Full Syntax | Action | PWM Value | Percentage | Response |
|---------|-------------|--------|-----------|------------|----------|
| 1 | `%1#` | Low Speed | 77 | 30% | `OK\n` |
| 2 | `%2#` | Medium Speed | 153 | 60% | `OK\n` |
| 3 | `%3#` | High Speed | 255 | 100% | `OK\n` |

**Notes:**
- Speed persists across movement commands
- Default speed on startup: Medium (60%)
- Speed commands work in all modes

### Mode Commands

| Command | Full Syntax | Action | Description | Response |
|---------|-------------|--------|-------------|----------|
| A | `%A#` | Auto Mode | Enable ultrasonic obstacle avoidance | `OK\n` |
| T | `%T#` | Line Follow | Enable IR sensor line tracking | `OK\n` |

**Notes:**
- Send `%S#` to exit Auto/Line Follow and return to Manual mode
- Auto mode requires HC-SR04 ultrasonic sensor
- Line Follow mode requires 3x IR sensors

## Response Messages

### From ESP32 to App

The ESP32 can send responses back to the app:

| Response | Meaning | When Sent |
|----------|---------|-----------|
| `OK\n` | Command executed successfully | After each valid command |
| `ERR\n` | Command failed or unknown | Invalid command received |
| `BAT:<level>\n` | Battery level | Periodic (if implemented) |

**Format:**
- Responses are terminated with newline (`\n`)
- Case-sensitive
- Sent immediately after processing command

### Example Communication Flow

```
App → ESP32:  %3#        (Set high speed)
ESP32 → App:  OK

App → ESP32:  %F#        (Move forward)
ESP32 → App:  OK

App → ESP32:  %S#        (Stop)
ESP32 → App:  OK

App → ESP32:  %X#        (Invalid command)
ESP32 → App:  ERR
```

## Command Sequences

### Typical Control Flow

1. **Connection**:
   ```
   App connects to "ESP32_CAR" via Bluetooth
   ESP32 is ready, waiting for commands
   ```

2. **Set Speed**:
   ```
   App → %2#    (Set medium speed)
   ESP32 → OK
   ```

3. **Movement**:
   ```
   App → %F#    (Forward for 1 second)
   ESP32 → OK
   [1 second delay in app]
   App → %S#    (Stop)
   ESP32 → OK
   ```

4. **Turn**:
   ```
   App → %L#    (Turn left for 0.5 seconds)
   ESP32 → OK
   [0.5 second delay in app]
   App → %S#    (Stop)
   ESP32 → OK
   ```

### Auto Mode Sequence

```
App → %A#         (Enable auto mode)
ESP32 → OK
[ESP32 now controls car autonomously]
[Car avoids obstacles using ultrasonic sensor]

App → %S#         (Stop and exit auto mode)
ESP32 → OK
[Back to manual control]
```

## Implementation Details

### ESP32 (Receiver) Side

**Parsing Algorithm:**

```cpp
void handleBluetoothData() {
  while (SerialBT.available()) {
    char inChar = SerialBT.read();
    
    if (inChar == '%') {           // Start delimiter
      commandStarted = true;
      bufferIndex = 0;
    } 
    else if (inChar == '#') {      // End delimiter
      if (commandStarted && bufferIndex > 0) {
        commandBuffer[bufferIndex] = '\0';
        processCommand(commandBuffer[0]);
      }
      commandStarted = false;
      bufferIndex = 0;
    } 
    else if (commandStarted) {     // Command character
      commandBuffer[bufferIndex++] = inChar;
    }
  }
}
```

**Command Processing:**

```cpp
void processCommand(char cmd) {
  switch(cmd) {
    case 'F': moveForward(); SerialBT.println("OK"); break;
    case 'B': moveBackward(); SerialBT.println("OK"); break;
    case 'L': turnLeft(); SerialBT.println("OK"); break;
    case 'R': turnRight(); SerialBT.println("OK"); break;
    case 'S': stopMotors(); SerialBT.println("OK"); break;
    case '1': setSpeed(SPEED_LOW); SerialBT.println("OK"); break;
    case '2': setSpeed(SPEED_MEDIUM); SerialBT.println("OK"); break;
    case '3': setSpeed(SPEED_HIGH); SerialBT.println("OK"); break;
    case 'A': enableAutoMode(); SerialBT.println("OK"); break;
    case 'T': enableLineFollow(); SerialBT.println("OK"); break;
    default: SerialBT.println("ERR"); break;
  }
}
```

### React Native (Sender) Side

**Sending Commands:**

```typescript
const sendCommand = async (command: string) => {
  if (!selectedDevice) return;
  
  try {
    const fullCommand = `%${command}#`;
    await selectedDevice.write(fullCommand);
    console.log(`Sent: ${fullCommand}`);
  } catch (error) {
    console.error('Failed to send command:', error);
  }
};

// Usage
sendCommand('F');  // Sends "%F#"
sendCommand('3');  // Sends "%3#"
```

**Receiving Responses (Optional):**

```typescript
useEffect(() => {
  if (!selectedDevice) return;
  
  const subscription = selectedDevice.onDataReceived((data) => {
    const response = data.data; // "OK\n" or "ERR\n"
    console.log('ESP32 response:', response);
    
    if (response.startsWith('BAT:')) {
      const level = response.split(':')[1];
      setBatteryLevel(level);
    }
  });
  
  return () => subscription.remove();
}, [selectedDevice]);
```

## Error Handling

### Common Issues

| Issue | Cause | Solution |
|-------|-------|----------|
| No response from ESP32 | Bluetooth disconnected | Check connection, retry |
| `ERR` response | Invalid command | Check command format |
| Command ignored | Wrong mode (Auto/Line) | Send `%S#` to switch to manual |
| Delayed response | Buffer overflow | Reduce command frequency |

### Timeout Handling

The app should implement timeouts:

```typescript
const sendCommandWithTimeout = async (command: string, timeout = 1000) => {
  const promise = sendCommand(command);
  const timeoutPromise = new Promise((_, reject) => 
    setTimeout(() => reject(new Error('Timeout')), timeout)
  );
  
  try {
    await Promise.race([promise, timeoutPromise]);
  } catch (error) {
    console.error('Command timeout:', command);
    // Handle timeout (retry, show error, etc.)
  }
};
```

## Protocol Extensions

### Future Enhancements

#### 1. Multi-Character Commands

```
Current:  %F#
Extended: %FWD#  %SPEED:80#  %LED:ON#
```

#### 2. Binary Protocol

For efficiency, could use binary:

```
[START_BYTE][COMMAND][PARAM][CHECKSUM][END_BYTE]
0xAA        0x01      0x50    0xFB       0x55
```

#### 3. JSON Protocol

For complex data:

```json
{
  "cmd": "move",
  "dir": "forward",
  "speed": 80,
  "duration": 1000
}
```

#### 4. Telemetry Data

ESP32 could send periodic status:

```
Status format: #<TYPE>:<VALUE>#

Examples:
#BAT:75#         Battery 75%
#DIST:15#        Obstacle at 15cm
#SPEED:153#      Current speed PWM
#TEMP:45#        Temperature 45°C
```

## Testing Protocol

### Using Serial Bluetooth Terminal (Android)

1. Install "Serial Bluetooth Terminal" app
2. Connect to "ESP32_CAR"
3. Send commands manually:
   ```
   %F#   → Should move forward
   %S#   → Should stop
   %3#   → Should increase speed
   %R#   → Should turn right
   ```

### Using Arduino Serial Monitor

For testing without Bluetooth:

```cpp
void loop() {
  // Test from USB Serial instead of Bluetooth
  if (Serial.available()) {
    char cmd = Serial.read();
    processCommand(cmd);
  }
}
```

Type commands directly: `F`, `B`, `L`, `R`, `S`, etc.

### Protocol Analyzer

Log all commands for debugging:

```cpp
void processCommand(char cmd) {
  Serial.print("Received: %");
  Serial.print(cmd);
  Serial.println("#");
  
  unsigned long timestamp = millis();
  Serial.print("Timestamp: ");
  Serial.println(timestamp);
  
  // Process command...
}
```

## Performance Considerations

### Latency

- **Bluetooth Classic latency**: ~50-100ms
- **Command processing**: <1ms
- **Motor response**: ~10-20ms
- **Total latency**: ~60-120ms

### Throughput

- **Baud rate**: 115200 bps
- **Command size**: 3 bytes (24 bits)
- **Theoretical max**: ~4800 commands/second
- **Practical max**: ~20-50 commands/second (with app delays)

### Best Practices

1. **Don't spam commands**: Add 50-100ms delay between commands
2. **Use stop command**: Always send `%S#` when releasing button
3. **Handle disconnection**: Detect and reconnect gracefully
4. **Queue commands**: If needed, implement command queue on app side

## Security Considerations

### Current Implementation

- ⚠️ No encryption (Bluetooth Classic SPP is unencrypted by default)
- ⚠️ No authentication beyond Bluetooth pairing
- ⚠️ No command validation (relies on protocol format)

### Recommendations

For production or public use:

1. **Add command validation**: Verify commands are from authenticated source
2. **Implement rate limiting**: Prevent command flooding
3. **Use Bluetooth encryption**: Enable link-level encryption
4. **Add watchdog**: Auto-stop if no commands received for X seconds

```cpp
// Watchdog example
unsigned long lastCommandTime = 0;
const unsigned long WATCHDOG_TIMEOUT = 5000; // 5 seconds

void loop() {
  if (millis() - lastCommandTime > WATCHDOG_TIMEOUT) {
    stopMotors(); // Safety stop
  }
  
  handleBluetoothData();
  // ...
}

void processCommand(char cmd) {
  lastCommandTime = millis(); // Reset watchdog
  // Process command...
}
```

## Summary

The protocol is intentionally simple for:
- ✅ Easy debugging (human-readable)
- ✅ Low overhead (3 bytes per command)
- ✅ Reliable parsing (clear delimiters)
- ✅ Extensible (can add more commands)

For most use cases, this protocol is sufficient and efficient.

---

**Questions?** Check the main [README](../esp32-car-controller/README.md) or [troubleshooting guide](troubleshooting.md).
