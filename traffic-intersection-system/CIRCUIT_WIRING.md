# Traffic Intersection - Circuit Wiring Guide

## Components Required

### Electronics
- 1x Arduino Uno (or compatible board)
- 6x LEDs (2 Red, 2 Yellow, 2 Green)
- 6x 220Ω resistors
- 1x Breadboard
- Jumper wires (male-to-male)
- USB cable for Arduino

### Optional
- Traffic light housing/casing
- Power supply (if not using USB)

## Pin Connections

### North-South Traffic Light (Set 1)
| Component | Arduino Pin | Resistor | Ground |
|-----------|-------------|----------|--------|
| Red LED   | Pin 13      | 220Ω     | GND    |
| Yellow LED| Pin 12      | 220Ω     | GND    |
| Green LED | Pin 11      | 220Ω     | GND    |

### East-West Traffic Light (Set 2)
| Component | Arduino Pin | Resistor | Ground |
|-----------|-------------|----------|--------|
| Red LED   | Pin 10      | 220Ω     | GND    |
| Yellow LED| Pin 9       | 220Ω     | GND    |
| Green LED | Pin 8       | 220Ω     | GND    |

## Wiring Steps

### Step 1: Power Rails
1. Connect Arduino GND to the breadboard's negative rail (blue/black line)
2. This provides a common ground for all LEDs

### Step 2: North-South Traffic Light (Pins 13, 12, 11)
1. **Red LED:**
   - Long leg (anode) → 220Ω resistor → Arduino Pin 13
   - Short leg (cathode) → Breadboard ground rail

2. **Yellow LED:**
   - Long leg (anode) → 220Ω resistor → Arduino Pin 12
   - Short leg (cathode) → Breadboard ground rail

3. **Green LED:**
   - Long leg (anode) → 220Ω resistor → Arduino Pin 11
   - Short leg (cathode) → Breadboard ground rail

### Step 3: East-West Traffic Light (Pins 10, 9, 8)
1. **Red LED:**
   - Long leg (anode) → 220Ω resistor → Arduino Pin 10
   - Short leg (cathode) → Breadboard ground rail

2. **Yellow LED:**
   - Long leg (anode) → 220Ω resistor → Arduino Pin 9
   - Short leg (cathode) → Breadboard ground rail

3. **Green LED:**
   - Long leg (anode) → 220Ω resistor → Arduino Pin 8
   - Short leg (cathode) → Breadboard ground rail

## LED Polarity
**IMPORTANT:** LEDs are polarity-sensitive!
- **Anode (long leg, +)**: Connects to Arduino pin through resistor
- **Cathode (short leg, -, flat edge)**: Connects to ground

## Resistor Calculation
- Arduino output: 5V
- LED forward voltage: ~2V (Red), ~2.2V (Yellow/Green)
- LED forward current: 20mA
- Resistor = (5V - 2V) / 0.02A = 150Ω minimum
- Using 220Ω provides safe operation with ~13mA current

## Circuit Diagram Reference
The circuit follows the layout shown in the provided diagram:
- Two sets of three LEDs each (representing two traffic lights)
- Each LED protected by a current-limiting resistor
- Common ground configuration
- Digital pins 8-13 for control

## Testing Individual Components

### Test Individual LEDs
Before final assembly, test each LED:
```cpp
void setup() {
  pinMode(13, OUTPUT);
}

void loop() {
  digitalWrite(13, HIGH);
  delay(1000);
  digitalWrite(13, LOW);
  delay(1000);
}
```

Change the pin number to test each LED individually.

## Troubleshooting

### LED Not Lighting
- Check polarity (long leg to resistor/pin, short leg to ground)
- Verify resistor connections
- Test LED with a 3V coin cell battery
- Check pin number in code matches physical connection

### Dim LEDs
- Resistor value might be too high
- Check power supply voltage
- Verify good connections (no loose wires)

### Wrong LED Lighting
- Double-check pin assignments in code
- Verify wire connections match the pin diagram

## Safety Notes
- Never connect LEDs directly to Arduino pins without resistors
- Don't exceed 40mA per pin (20mA recommended)
- Total current from all pins should not exceed 200mA
- Use external power supply for more than 6 LEDs

## Extension Ideas
- Add pedestrian crossing buttons (digital inputs)
- Include pedestrian walk signals (additional LEDs)
- Add an LCD display for countdown timer
- Implement night mode (blinking yellow)
- Add traffic sensors using ultrasonic or IR sensors
