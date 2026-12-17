const int trigPin   = 3;
const int echoPin   = 2;
const int ledPin    = 15;
const int buttonPin = 20;   // GP20 (physical pin 26)
const int potPin    = 26;   // GP26 = ADC0

const int MIN_DIST = 5;     // cm
const int MAX_DIST = 100;   // cm

// Modes
const int MODE_SOLID = 0;
const int MODE_BLINK = 1;
const int MODE_OFF   = 2;
int mode = MODE_SOLID;

// Button debounce
bool lastButtonState = HIGH;
bool stableState = HIGH;
unsigned long lastDebounce = 0;
const unsigned long DEBOUNCE_MS = 50;

// Blink timing
unsigned long lastBlink = 0;
bool blinkState = false;

// Distance reading timing
unsigned long lastMeasure = 0;
float distance = -1;
int alertDistance = 30;

float readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2;
}

int readAlertDistance() {
  // Average a few samples to reduce noise
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(potPin);
  int raw = sum / 8;                       // 0..1023
  return map(raw, 0, 1023, MIN_DIST, MAX_DIST);
}

void checkButton() {
  bool reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounce = millis();
  }
  if ((millis() - lastDebounce) > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {              // button pressed
      mode = (mode + 1) % 3;
      Serial.print("Mode changed to: ");
      Serial.println(mode == MODE_SOLID ? "SOLID" :
                     mode == MODE_BLINK ? "BLINK" : "OFF");
    }
  }
  lastButtonState = reading;
}

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);        // button between GP20 and GND
  analogReadResolution(10);                // 0..1023
}

void loop() {
  checkButton();

  // Measure every 100 ms (without blocking the button check)
  if (millis() - lastMeasure >= 100) {
    lastMeasure = millis();
    distance = readDistanceCm();
    alertDistance = readAlertDistance();

    Serial.print("Distance: ");
    if (distance < 0) Serial.print("--");
    else Serial.print(distance, 1);
    Serial.print(" cm | Alert at: ");
    Serial.print(alertDistance);
    Serial.println(" cm");
  }

  bool objectClose = (distance > 0 && distance < alertDistance);

  if (mode == MODE_OFF || !objectClose) {
    digitalWrite(ledPin, LOW);
  } else if (mode == MODE_SOLID) {
    digitalWrite(ledPin, HIGH);
  } else if (mode == MODE_BLINK) {
    if (millis() - lastBlink >= 200) {
      lastBlink = millis();
      blinkState = !blinkState;
    }
    digitalWrite(ledPin, blinkState);
  }
}
