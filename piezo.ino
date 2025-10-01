const int PIEZO_PIN = 2;   // Connect to module DOUT
const int LED_PIN   = 13;  // Built-in LED on Arduino

int vibrationCount = 0;     
int lastState = HIGH;       
unsigned long lastDetectTime = 0;
const unsigned long cooldown = 200; // Ignore counts within 200ms (prevent false multiple triggers)

void setup() {
  pinMode(PIEZO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(9600);
}

void loop() {
  int state = digitalRead(PIEZO_PIN);

  // Detect only when signal changes from HIGH to LOW
  if (lastState == HIGH && state == LOW) {
    unsigned long now = millis();
    if (now - lastDetectTime > cooldown) {
      vibrationCount++;
      Serial.print("Hit detected! Count: ");
      Serial.println(vibrationCount);

      digitalWrite(LED_PIN, HIGH);  // Turn LED on
      lastDetectTime = now;
    }
  }

  // Save current state
  lastState = state;

  // Keep LED on only for a short time (200ms)
  if (millis() - lastDetectTime > cooldown) {
    digitalWrite(LED_PIN, LOW);
  }

  delay(5); // Small delay to prevent bouncing
}
