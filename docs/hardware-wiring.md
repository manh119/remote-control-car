# Hardware Wiring Guide - ESP32 Car Controller

Complete wiring diagrams and assembly instructions for building your Bluetooth-controlled robot car.

## Table of Contents

1. [Component List](#component-list)
2. [Wiring Diagrams](#wiring-diagrams)
3. [Step-by-Step Assembly](#step-by-step-assembly)
4. [Power Supply Setup](#power-supply-setup)
5. [Testing](#testing)

## Component List

### Essential Components (Minimum Setup)

| Component | Quantity | Specifications | Purpose |
|-----------|----------|----------------|---------|
| ESP32 DevKit | 1 | ESP32-WROOM-32 or similar | Microcontroller |
| L298N Motor Driver | 1 | Dual H-Bridge | Control DC motors |
| DC Motors | 4 | 3-6V, with gearbox | Drive wheels |
| Robot Car Chassis | 1 | 2WD or 4WD | Frame structure |
| Wheels | 4 | Compatible with motors | Movement |
| Battery Holder | 1 | 6x AA or 2S LiPo | Power source |
| Batteries | 6 AA or 1x 2S LiPo | 7.4V - 9V | Power |
| Jumper Wires | 20+ | Male-to-Female, Male-to-Male | Connections |
| USB Cable | 1 | Micro-USB or USB-C | Programming |

### Optional Components

| Component | Quantity | Purpose |
|-----------|----------|---------|
| HC-SR04 Ultrasonic | 1 | Obstacle detection (Auto mode) |
| IR Sensor Modules | 3 | Line following |
| LEDs | 2-4 | Status indicators / headlights |
| Buzzer | 1 | Sound effects |
| Resistors | 4 | 220Ω for LEDs |
| Switch | 1 | Power on/off |
| Breadboard | 1 | Prototyping (optional) |

## Wiring Diagrams

### Complete System Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                    ESP32 Car System                         │
└─────────────────────────────────────────────────────────────┘

                    ┌──────────────────┐
                    │     ESP32        │
                    │   DevKit Board   │
                    │                  │
                    │  VIN  3.3V  GND  │
                    │   │    │    │    │
                    └───┼────┼────┼────┘
                        │    │    │
                    ┌───┼────┴────┼────────────────┐
                    │   │  ┌──────┼──────┐         │
                    │   │  │      │      │         │
              5V ───┼───┘  │      │      │         │
                    │      │      │      │         │
    ┌───────────────┼──────┘      └──────┼─────────┼─────┐
    │               │                    │         │     │
    │           ┌───┴────────────────────┴───┐     │     │
    │           │       L298N Motor Driver   │     │     │
    │           │                            │     │     │
    │           │  IN1 IN2 IN3 IN4 ENA ENB  │     │     │
    │           │   │   │   │   │   │   │   │     │     │
    │           └───┼───┼───┼───┼───┼───┼───┘     │     │
    │               │   │   │   │   │   │         │     │
    │           ┌───┴───┴───┴───┴───┴───┴───┐     │     │
    │           │   GPIO Pins on ESP32      │     │     │
    │           │   27 26 25 33 14 12       │     │     │
    │           └───────────────────────────┘     │     │
    │                                             │     │
    │   Motors ◄─── OUT1 OUT2 OUT3 OUT4 ─────────┘     │
    │                                                   │
    │   Battery + ──────► +12V (Power In)              │
    │   Battery - ──────► GND ──────────────────────────┘

```

### Detailed L298N to ESP32 Connections

```
┌────────────────┐                    ┌─────────────────┐
│     ESP32      │                    │     L298N       │
│                │                    │  Motor Driver   │
│         GPIO 27├────────────────────┤IN1 (Motor A +)  │
│         GPIO 26├────────────────────┤IN2 (Motor A -)  │
│         GPIO 25├────────────────────┤IN3 (Motor B +)  │
│         GPIO 33├────────────────────┤IN4 (Motor B -)  │
│         GPIO 14├────────────────────┤ENA (A Speed)    │
│         GPIO 12├────────────────────┤ENB (B Speed)    │
│                │                    │                 │
│            GND ├────────────────────┤GND              │
│            VIN ├────────────────────┤+5V (Out)        │
│                │                    │                 │
└────────────────┘                    └─────────────────┘
                                              │
                                              │
                                      ┌───────┴──────┐
                                      │              │
                              +12V ◄──┤ Battery +    │
                               GND ◄──┤ Battery -    │
                                      │              │
                                      └──────────────┘

            Motor Connections on L298N:
            
            OUT1 ───┐
            OUT2 ───┼──► Left Motors (Motor A)
                    │
            OUT3 ───┐
            OUT4 ───┼──► Right Motors (Motor B)
```

### Pin Assignment Table

| ESP32 Pin | Function | Connects To | Signal Type |
|-----------|----------|-------------|-------------|
| GPIO 14 | ENA | L298N ENA | PWM (Speed Control A) |
| GPIO 27 | IN1 | L298N IN1 | Digital (Direction A+) |
| GPIO 26 | IN2 | L298N IN2 | Digital (Direction A-) |
| GPIO 12 | ENB | L298N ENB | PWM (Speed Control B) |
| GPIO 25 | IN3 | L298N IN3 | Digital (Direction B+) |
| GPIO 33 | IN4 | L298N IN4 | Digital (Direction B-) |
| VIN | Power In | L298N +5V Out | Power (5V) |
| GND | Ground | L298N GND | Ground |

### Optional Sensors

#### Ultrasonic Sensor (HC-SR04)

```
ESP32          HC-SR04
GPIO 5  ────── TRIG
GPIO 18 ────── ECHO
5V      ────── VCC
GND     ────── GND
```

#### IR Sensors (Line Following)

```
ESP32          IR Sensors
GPIO 19 ────── Left Sensor OUT
GPIO 21 ────── Center Sensor OUT
GPIO 22 ────── Right Sensor OUT
5V      ────── VCC (all 3)
GND     ────── GND (all 3)
```

#### LED Indicators

```
ESP32          LED
GPIO 2  ────── LED Anode (+) ─── 220Ω Resistor ─── GND

For multiple LEDs:
GPIO 2  ────── Status LED (Blue)
GPIO 4  ────── Headlight Left (White)
GPIO 16 ────── Headlight Right (White)
GPIO 17 ────── Brake Light (Red)
```

## Step-by-Step Assembly

### Step 1: Prepare the Chassis

1. Assemble the robot car chassis according to manufacturer instructions
2. Mount the 4 DC motors to the chassis
3. Attach wheels to motor shafts
4. Secure the chassis parts with screws

### Step 2: Mount the Components

1. **L298N Motor Driver**: Mount on top of chassis using screws or double-sided tape
2. **ESP32**: Place near the L298N, secure with tape or standoffs
3. **Battery Holder**: Mount underneath chassis or at the rear
4. **Optional Sensors**: Mount ultrasonic at front, IR sensors at bottom front

### Step 3: Wire the Motors to L298N

```
Motor Configuration for 4WD:

Left Side Motors:
  Front Left Motor (+) ──┐
  Rear Left Motor (+)  ──┼──► OUT1 (L298N)
  
  Front Left Motor (-) ──┐
  Rear Left Motor (-)  ──┼──► OUT2 (L298N)

Right Side Motors:
  Front Right Motor (+) ─┐
  Rear Right Motor (+) ──┼──► OUT3 (L298N)
  
  Front Right Motor (-) ─┐
  Rear Right Motor (-) ──┼──► OUT4 (L298N)
```

**Important Notes:**
- Wire motors on the same side in parallel
- Use appropriate wire gauge (22-24 AWG recommended)
- Ensure good connections (solder or use terminal blocks)
- If motors run backward, swap the + and - wires

### Step 4: Connect ESP32 to L298N

Use jumper wires (Female-to-Female or Female-to-Male depending on your boards):

1. **Control Pins** (6 wires):
   ```
   ESP32 GPIO 27 → L298N IN1
   ESP32 GPIO 26 → L298N IN2
   ESP32 GPIO 25 → L298N IN3
   ESP32 GPIO 33 → L298N IN4
   ESP32 GPIO 14 → L298N ENA
   ESP32 GPIO 12 → L298N ENB
   ```

2. **Ground Connection** (1 wire):
   ```
   ESP32 GND → L298N GND
   ```

3. **Power Connection** (1 wire):
   ```
   L298N +5V (output) → ESP32 VIN
   ```

**⚠️ Critical**: Remove the ENA and ENB jumpers on L298N if present (we're using PWM control)

### Step 5: Connect Power Supply

#### For 6x AA Batteries (9V):

```
Battery Holder (+) ────► L298N +12V terminal
Battery Holder (-) ────► L298N GND terminal
```

#### For 2S LiPo Battery (7.4V):

```
LiPo (+) ────► L298N +12V terminal
LiPo (-) ────► L298N GND terminal
```

**⚠️ Important Power Notes:**
- **Never connect battery directly to ESP32** - it can handle max 12V on VIN
- L298N +5V output is limited to ~500mA - suitable for ESP32
- Use a switch between battery and L298N for easy power control
- Check polarity before connecting power!

### Step 6: Add Optional Sensors (if using)

Follow the diagrams in the [Optional Sensors](#optional-sensors) section above.

### Step 7: Cable Management

1. Bundle wires together with zip ties
2. Keep motor wires separate from signal wires to reduce interference
3. Leave enough slack for steering/movement
4. Secure loose wires to prevent tangling with wheels

## Power Supply Setup

### Battery Options Comparison

| Type | Voltage | Capacity | Pros | Cons |
|------|---------|----------|------|------|
| 6x AA | 9V | 2000mAh | Cheap, easy to replace | Heavy, lower capacity |
| 2S LiPo | 7.4V | 1000-3000mAh | Lightweight, high discharge | Needs charger, careful handling |
| 9V Battery | 9V | 500mAh | Compact | Very low capacity |

### Recommended: 2S LiPo (7.4V)

**Advantages:**
- Lightweight
- High discharge rate (good for motors)
- Rechargeable
- Consistent voltage

**Wiring with LiPo:**

```
┌──────────────┐
│  2S LiPo     │
│  7.4V        │
│              │
│  (+) ────────┼───► [Switch] ───► L298N +12V
│              │
│  (-) ────────┼───────────────── L298N GND
│              │
└──────────────┘
```

**⚠️ LiPo Safety:**
- Never discharge below 3.0V per cell (6.0V total)
- Use a LiPo charger (not regular charger)
- Store at ~3.8V per cell for long term
- Don't over-discharge or risk fire

### Adding a Voltage Monitor

For battery safety, add a voltage divider to monitor battery:

```
Battery + ────┬──── To L298N
              │
            [10kΩ]
              │
              ├──── GPIO 34 (Analog In)
              │
            [10kΩ]
              │
            GND
```

Read voltage in code:
```cpp
int raw = analogRead(34);
float voltage = raw * (3.3 / 4095.0) * 2; // Times 2 for divider
```

## Testing

### Pre-Power Tests

1. **Visual Inspection**: Check all connections match the diagrams
2. **Continuity Test**: Use multimeter to verify connections
3. **Polarity Check**: Verify battery polarity before connecting
4. **Short Circuit Check**: Ensure no wires are touching that shouldn't

### Power-On Tests

1. **Connect USB** (not battery yet) to ESP32
2. **Upload code** via Arduino IDE
3. **Check Serial Monitor**: Should see "ESP32 Car Controller Starting..."
4. **Disconnect USB**
5. **Connect battery** to L298N
6. **Observe LED** on ESP32: Should power on
7. **Check for smoke/heat**: If anything smells burnt, disconnect immediately!

### Motor Tests

1. **Open Serial Bluetooth Terminal** on Android phone
2. **Connect to "ESP32_CAR"**
3. **Send test commands**:
   ```
   %3#  → Set high speed
   %F#  → Should move forward (2 seconds)
   %S#  → Stop
   %B#  → Should move backward
   %S#  → Stop
   %L#  → Should turn left
   %S#  → Stop
   %R#  → Should turn right
   %S#  → Stop
   ```

### Troubleshooting Common Issues

#### Motors don't run:
- ✅ Check battery is charged
- ✅ Verify ENA/ENB jumpers are removed
- ✅ Check motor wire connections to L298N
- ✅ Test motors directly with battery (disconnect from L298N first)

#### ESP32 won't power on:
- ✅ Check VIN connection from L298N +5V
- ✅ Verify L298N is powered (has +5V output)
- ✅ Try powering ESP32 via USB separately

#### Motors run when they shouldn't:
- ✅ Check IN1-IN4 connections
- ✅ Verify GPIO pins in code match your wiring
- ✅ Check for shorts between wires

#### Bluetooth won't connect:
- ✅ ESP32 needs power from battery (USB power may not be enough for BT)
- ✅ Check Serial Monitor shows "Bluetooth device started"
- ✅ Reset ESP32 and try pairing again

## Maintenance

### Regular Checks

- **Weekly**: Check all wire connections are secure
- **Weekly**: Clean wheels and motor shafts
- **Monthly**: Check battery voltage and health
- **Monthly**: Tighten any loose screws on chassis

### Battery Care

- **LiPo**: Never over-discharge, store at 3.8V/cell
- **AA**: Replace when car becomes sluggish
- **Always**: Disconnect battery when not in use for long periods

## Safety Tips

⚠️ **Important Safety Guidelines:**

1. **Always** disconnect battery when working on electronics
2. **Never** short circuit battery terminals
3. **Don't** exceed voltage ratings (ESP32 max 12V on VIN)
4. **Use** proper gauge wire for motor connections
5. **Add** a fuse (optional but recommended) between battery and L298N
6. **Keep** LiPo batteries away from flammable materials
7. **Monitor** for overheating during extended use

## Next Steps

After assembly is complete:

1. ✅ Test all movements (Forward, Back, Left, Right)
2. ✅ Test all speed levels (Low, Medium, High)
3. ✅ Test with React Native app
4. ✅ Calibrate motor speeds if car doesn't drive straight
5. ✅ Add optional sensors if desired
6. ✅ Customize and improve!

## Resources

- [L298N Datasheet](https://www.st.com/resource/en/datasheet/l298.pdf)
- [ESP32 Pinout Reference](https://randomnerdtutorials.com/esp32-pinout-reference-gpios/)
- [Motor Driver Tutorial](https://lastminuteengineers.com/l298n-dc-stepper-driver-arduino-tutorial/)

---

**Need Help?** Check the [troubleshooting.md](troubleshooting.md) guide or open an issue on GitHub.
