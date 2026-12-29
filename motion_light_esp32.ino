/*
  Motion Light - ESP32 + PIR + relay, with a night threshold
  Board: ESP32 DevKit v1 (30-pin), 3.3 V logic

  Pins used on ESP32:
    PIR_OUT    GPIO27  (HC-SR501 output, 3.3 V)
    RELAY      GPIO26  (active LOW relay module)
    LDR        GPIO34  (ADC1, input only)
    LED        GPIO2   (on-board LED mirrors the relay)

  The line you change to set how long the light stays on is HOLD_SECONDS below.
*/

// ---------- pins ----------
const int PIN_PIR   = 27;
const int PIN_RELAY = 26;
const int PIN_LDR   = 34;
const int PIN_LED   = 2;

// ---------- tuning (this is the block you edit) ----------
const int  HOLD_SECONDS     = 60;    // how long the light stays on after the last motion
const int  NIGHT_THRESHOLD  = 900;   // LDR reading below this = dark enough to switch on
const int  SAMPLE_MS        = 100;   // how often the PIR is checked
const bool RELAY_ACTIVE_LOW = true;  // most cheap relay boards are active LOW
const int  WARMUP_SECONDS   = 30;    // HC-SR501 needs ~30 s to settle after power up

unsigned long lastMotion = 0;
bool lightOn = false;

void setLight(bool on) {
  lightOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
  digitalWrite(PIN_RELAY, (on == RELAY_ACTIVE_LOW) ? LOW : HIGH);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  setLight(false);
  Serial.println("Motion light warming up");
  delay(WARMUP_SECONDS * 1000UL); // the PIR sends false triggers until it settles
  Serial.println("Ready");
}

int readDarkness() {
  long sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(PIN_LDR);
    delayMicroseconds(200);
  }
  return (int)(sum / 8);
}

void loop() {
  bool motion = digitalRead(PIN_PIR) == HIGH;
  int  light  = readDarkness();

  if (motion && light < NIGHT_THRESHOLD) {
    lastMotion = millis();
    if (!lightOn) {
      setLight(true);
      Serial.println("motion: light on");
    }
  }

  if (lightOn && (millis() - lastMotion) > (unsigned long)HOLD_SECONDS * 1000UL) {
    setLight(false);
    Serial.println("hold expired: light off");
  }

  delay(SAMPLE_MS);
}
