// Roach — light-avoiding robot
// When the light sensor reads above a threshold, the motors run briefly
// in one direction, then flip on the next bright reading (back-and-forth escape).

// 1 = first escape pattern, 0 = alternate pattern (used after each bright event)
bool direction = 1;

void setup() {
  // Motor driver inputs (two channels: left pair 16/17, right pair 27/18)
  pinMode(16, OUTPUT);
  pinMode(17, OUTPUT);
  pinMode(27, OUTPUT);
  pinMode(18, OUTPUT);

  // Serial monitor at 9600 baud — prints raw light sensor values for tuning
  Serial.begin(9600);
}

void loop() {
  // Light-dependent resistor (or similar) on GPIO 36 (ADC1)
  int lux = analogRead(36);
  Serial.println(lux);

  if (lux > 2800) {
    // Bright light: drive motors in the current escape direction
    if (direction == 1) {
      digitalWrite(17, HIGH);
      digitalWrite(16, LOW);

      digitalWrite(18, HIGH);
      digitalWrite(27, LOW);
    } else {
      digitalWrite(16, HIGH);
      digitalWrite(17, LOW);

      digitalWrite(27, HIGH);
      digitalWrite(18, LOW);
    }

    delay(1000);       // Run motors for 1 second per bright detection
    direction = !direction;  // Next bright hit uses the opposite direction
  } else {
    // Dim enough: stop all motors
    digitalWrite(17, LOW);
    digitalWrite(16, LOW);

    digitalWrite(18, LOW);
    digitalWrite(27, LOW);
  }
}
