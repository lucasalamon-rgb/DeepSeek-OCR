# Traffic Intersection Control System

A fully functional 4-way traffic intersection control system built with Arduino. This project simulates real-world traffic light behavior with proper timing sequences and safety features.

## Features

- **Two-way Traffic Control**: North-South and East-West traffic light sets
- **Realistic Timing**: Configurable green, yellow, and red light durations
- **Safety Buffer**: All-red phase between transitions to prevent accidents
- **Serial Monitoring**: Real-time status updates via Serial Monitor
- **Modular Code**: Easy to understand and modify

## Demo

The system cycles through these phases:
1. North-South: GREEN | East-West: RED (5 seconds)
2. North-South: YELLOW | East-West: RED (2 seconds)
3. **Safety Phase**: ALL RED (1 second)
4. North-South: RED | East-West: GREEN (5 seconds)
5. North-South: RED | East-West: YELLOW (2 seconds)
6. **Safety Phase**: ALL RED (1 second)
7. Repeat...

## Components

- 1x Arduino Uno (or compatible)
- 6x LEDs (2 Red, 2 Yellow, 2 Green)
- 6x 220Ω resistors
- 1x Breadboard
- Jumper wires
- USB cable

**Total Cost**: ~$20-30 USD

## Quick Start

### 1. Hardware Setup

See [CIRCUIT_WIRING.md](CIRCUIT_WIRING.md) for detailed wiring instructions.

**Quick Pin Reference:**
```
North-South Light:        East-West Light:
├─ Red    → Pin 13       ├─ Red    → Pin 10
├─ Yellow → Pin 12       ├─ Yellow → Pin 9
└─ Green  → Pin 11       └─ Green  → Pin 8
```

### 2. Software Setup

1. **Install Arduino IDE**
   - Download from [arduino.cc](https://www.arduino.cc/en/software)
   - Install for your operating system

2. **Upload the Code**
   ```bash
   # Open the Arduino IDE
   # File → Open → Select traffic_intersection.ino
   # Tools → Board → Arduino Uno
   # Tools → Port → Select your Arduino's port
   # Click Upload button (→)
   ```

3. **Monitor Output**
   - Open Serial Monitor (Tools → Serial Monitor)
   - Set baud rate to 9600
   - Watch the phase transitions in real-time

### 3. Run the System

Once uploaded, the system runs automatically:
- Traffic lights will begin cycling
- Serial Monitor shows current phase
- System runs continuously until powered off

## Customization

### Adjust Timing

Edit these constants in `traffic_intersection.ino`:

```cpp
const int GREEN_TIME = 5000;      // Green light duration (ms)
const int YELLOW_TIME = 2000;     // Yellow light duration (ms)
const int ALL_RED_TIME = 1000;    // Safety buffer duration (ms)
```

**Examples:**
- Rush hour (longer green): `GREEN_TIME = 10000` (10 seconds)
- Pedestrian-friendly: `YELLOW_TIME = 3000` (3 seconds)
- Extra safety: `ALL_RED_TIME = 2000` (2 seconds)

### Change Pin Assignments

Modify these constants if using different pins:

```cpp
// Traffic Light Set 1 (North-South)
const int NS_RED = 13;
const int NS_YELLOW = 12;
const int NS_GREEN = 11;

// Traffic Light Set 2 (East-West)
const int EW_RED = 10;
const int EW_YELLOW = 9;
const int EW_GREEN = 8;
```

## Project Structure

```
traffic-intersection-system/
├── traffic_intersection.ino    # Main Arduino sketch
├── CIRCUIT_WIRING.md           # Detailed wiring guide
├── README.md                   # This file
└── assets/
    └── circuit_diagram.png     # Circuit reference
```

## How It Works

### State Machine Logic

The system uses a sequential state machine:

```
[Phase 1] → [Phase 2] → [Safety] → [Phase 4] → [Phase 5] → [Safety] → Loop
   NS:G       NS:Y       All:R       EW:G       EW:Y       All:R
   EW:R       EW:R                   NS:R       NS:R
```

### Key Functions

- `northSouthGreen()` - Activates NS green light
- `eastWestRed()` - Activates EW red light
- `allRed()` - Safety state, all lights red
- `loop()` - Main control sequence

## Troubleshooting

### LEDs Not Lighting
1. Check LED polarity (long leg to resistor, short leg to ground)
2. Verify pin connections match code
3. Test with multimeter or known-good LED
4. Check for loose breadboard connections

### Wrong Sequence
1. Verify pin assignments in code match wiring
2. Check Serial Monitor for phase information
3. Re-upload code to Arduino

### Erratic Behavior
1. Check power supply (USB or external)
2. Verify all ground connections
3. Look for short circuits on breadboard
4. Check for damaged components

### Serial Monitor Issues
1. Verify baud rate is 9600
2. Check correct port is selected
3. Close other programs using the port

## Extensions & Improvements

### Beginner Level
- [ ] Add an LED to show system is powered on
- [ ] Create different timing profiles (day/night)
- [ ] Add a reset button

### Intermediate Level
- [ ] Add pedestrian crossing buttons
- [ ] Include walk/don't walk signals
- [ ] Add LCD display for countdown timer
- [ ] Implement emergency vehicle override (button)

### Advanced Level
- [ ] Traffic density sensors (ultrasonic/IR)
- [ ] Adaptive timing based on traffic
- [ ] Multiple intersection coordination
- [ ] Web interface for remote monitoring
- [ ] Data logging to SD card

## Code Examples

### Emergency Override

Add emergency vehicle priority:

```cpp
const int EMERGENCY_BUTTON = 2;

void setup() {
  // ... existing code ...
  pinMode(EMERGENCY_BUTTON, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(EMERGENCY_BUTTON) == LOW) {
    emergencyMode();
  }
  // ... normal operation ...
}

void emergencyMode() {
  allRed();
  delay(2000);
  northSouthGreen();
  // ... emergency sequence ...
}
```

### Night Mode (Blinking Yellow)

```cpp
void nightMode() {
  Serial.println("Night Mode: Blinking Yellow");
  while (true) {  // Run until reset
    digitalWrite(NS_YELLOW, HIGH);
    digitalWrite(EW_YELLOW, HIGH);
    delay(500);
    digitalWrite(NS_YELLOW, LOW);
    digitalWrite(EW_YELLOW, LOW);
    delay(500);
  }
}
```

## Learning Resources

- [Arduino Official Tutorials](https://www.arduino.cc/en/Tutorial/HomePage)
- [Traffic Light Control Theory](https://en.wikipedia.org/wiki/Traffic_light_control_and_coordination)
- [LED Basics](https://learn.sparkfun.com/tutorials/light-emitting-diodes-leds)
- [Finite State Machines](https://www.arduino.cc/en/Tutorial/BuiltInExamples/StateChangeDetection)

## Safety Considerations

This is an educational project for learning embedded systems:
- **NOT** for real traffic control
- Keep away from actual roadways
- Supervise children during assembly
- Follow electrical safety practices

## License

This project is open source and available for educational purposes.

## Contributing

Improvements welcome! Consider:
- Bug fixes
- Feature additions
- Documentation improvements
- Circuit optimizations

## Support

Having issues? Check:
1. [CIRCUIT_WIRING.md](CIRCUIT_WIRING.md) - Detailed wiring guide
2. Troubleshooting section above
3. Arduino community forums
4. Component datasheets

## Credits

Based on the circuit diagram provided. Created as a complete educational traffic intersection control system demonstrating:
- Digital I/O control
- Timing sequences
- State machines
- Real-world system simulation

---

**Built with Arduino | Last Updated: 2025-11-14**
