const int PIEZO_PIN = 2;   // モジュールのDOUTを接続
const int LED_PIN   = 13;  // Arduino内蔵LED

int vibrationCount = 0;     
int lastState = HIGH;       
unsigned long lastDetectTime = 0;
const unsigned long cooldown = 200; // 200msはカウントしない（連続誤カウント防止）

void setup() {
  pinMode(PIEZO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(9600);
}

void loop() {
  int state = digitalRead(PIEZO_PIN);

  // HIGH→LOW に変化した瞬間だけ判定
  if (lastState == HIGH && state == LOW) {
    unsigned long now = millis();
    if (now - lastDetectTime > cooldown) {
      vibrationCount++;
      Serial.print("Hit detected! Count: ");
      Serial.println(vibrationCount);

      digitalWrite(LED_PIN, HIGH);  // LED点灯
      lastDetectTime = now;
    }
  }

  // 状態を保存
  lastState = state;

  // LEDは短時間だけ点灯（200ms）
  if (millis() - lastDetectTime > cooldown) {
    digitalWrite(LED_PIN, LOW);
  }

  delay(5); // 軽いチャタリング防止
}
