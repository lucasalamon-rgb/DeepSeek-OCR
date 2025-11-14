/*
 * Traffic Intersection Control System
 *
 * This program controls a 4-way traffic intersection with two sets of traffic lights.
 * Each set contains Red, Yellow, and Green LEDs.
 *
 * Circuit connections based on the diagram:
 * - Traffic Light Set 1 (North-South):
 *   Red: Pin 13
 *   Yellow: Pin 12
 *   Green: Pin 11
 *
 * - Traffic Light Set 2 (East-West):
 *   Red: Pin 10
 *   Yellow: Pin 9
 *   Green: Pin 8
 *
 * All LEDs are connected through 220Ω resistors to ground.
 */

// Traffic Light Set 1 (North-South)
const int NS_RED = 13;
const int NS_YELLOW = 12;
const int NS_GREEN = 11;

// Traffic Light Set 2 (East-West)
const int EW_RED = 10;
const int EW_YELLOW = 9;
const int EW_GREEN = 8;

// Timing constants (in milliseconds)
const int GREEN_TIME = 5000;      // 5 seconds
const int YELLOW_TIME = 2000;     // 2 seconds
const int ALL_RED_TIME = 1000;    // 1 second safety buffer

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("Traffic Intersection System Starting...");

  // Set all LED pins as outputs
  pinMode(NS_RED, OUTPUT);
  pinMode(NS_YELLOW, OUTPUT);
  pinMode(NS_GREEN, OUTPUT);

  pinMode(EW_RED, OUTPUT);
  pinMode(EW_YELLOW, OUTPUT);
  pinMode(EW_GREEN, OUTPUT);

  // Initial state: All red for safety
  allRed();
  delay(1000);

  Serial.println("System Ready");
}

void loop() {
  // Phase 1: North-South Green, East-West Red
  Serial.println("Phase 1: North-South GREEN");
  northSouthGreen();
  eastWestRed();
  delay(GREEN_TIME);

  // Phase 2: North-South Yellow, East-West Red
  Serial.println("Phase 2: North-South YELLOW");
  northSouthYellow();
  eastWestRed();
  delay(YELLOW_TIME);

  // Phase 3: All Red (safety buffer)
  Serial.println("Phase 3: All RED (transition)");
  allRed();
  delay(ALL_RED_TIME);

  // Phase 4: North-South Red, East-West Green
  Serial.println("Phase 4: East-West GREEN");
  northSouthRed();
  eastWestGreen();
  delay(GREEN_TIME);

  // Phase 5: North-South Red, East-West Yellow
  Serial.println("Phase 5: East-West YELLOW");
  northSouthRed();
  eastWestYellow();
  delay(YELLOW_TIME);

  // Phase 6: All Red (safety buffer)
  Serial.println("Phase 6: All RED (transition)");
  allRed();
  delay(ALL_RED_TIME);
}

// North-South traffic light control functions
void northSouthGreen() {
  digitalWrite(NS_RED, LOW);
  digitalWrite(NS_YELLOW, LOW);
  digitalWrite(NS_GREEN, HIGH);
}

void northSouthYellow() {
  digitalWrite(NS_RED, LOW);
  digitalWrite(NS_YELLOW, HIGH);
  digitalWrite(NS_GREEN, LOW);
}

void northSouthRed() {
  digitalWrite(NS_RED, HIGH);
  digitalWrite(NS_YELLOW, LOW);
  digitalWrite(NS_GREEN, LOW);
}

// East-West traffic light control functions
void eastWestGreen() {
  digitalWrite(EW_RED, LOW);
  digitalWrite(EW_YELLOW, LOW);
  digitalWrite(EW_GREEN, HIGH);
}

void eastWestYellow() {
  digitalWrite(EW_RED, LOW);
  digitalWrite(EW_YELLOW, HIGH);
  digitalWrite(EW_GREEN, LOW);
}

void eastWestRed() {
  digitalWrite(EW_RED, HIGH);
  digitalWrite(EW_YELLOW, LOW);
  digitalWrite(EW_GREEN, LOW);
}

// Turn all lights red
void allRed() {
  digitalWrite(NS_RED, HIGH);
  digitalWrite(NS_YELLOW, LOW);
  digitalWrite(NS_GREEN, LOW);

  digitalWrite(EW_RED, HIGH);
  digitalWrite(EW_YELLOW, LOW);
  digitalWrite(EW_GREEN, LOW);
}
