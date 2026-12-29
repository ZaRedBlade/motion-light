/*
  Motion Light - Arduino Uno + PIR + relay, with a night threshold
  Board: Arduino Uno / Nano, 5 V logic

  Pins used on Arduino Uno:
    PIR_OUT    D2   (HC-SR501 output)
    RELAY      D7
    LDR        A0
    LED        D13  (on-board LED mirrors the relay)

  Same logic as the ESP32 sketch. Differences: the ADC is 10 bit here, so
  NIGHT_THRESHOLD is a 0-1023 number instead of 0-4095, and the PIR is powered
  from 5 V (it still gives a 3.3 V logic high, which the Uno reads fine).
*/

const int PIN_PIR   = 2;
const int PIN_RELAY = 7;
const int PIN_LDR   = A0;
const int PIN_LED   = 13;

const int  HOLD_SECONDS     = 60;    // how long the light stays on after the last motion
const int  NIGHT_THRESHOLD  = 220;   // LDR reading below this = dark enough (0-1023)
const int  SAMPLE_MS        = 100;
const bool RELAY_ACTIVE_LOW = true;
const int  WARMUP_SECONDS   = 30;

unsigned long lastMotion = 0;
bool lightOn = false;

void setLight(bool on) {
  lightOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
  digitalWrite(PIN_RELAY, (on == RELAY_ACTIVE_LOW) ? LOW : HIGH);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  setLight(false);
  Serial.println("Motion light warming up");
  delay(WARMUP_SECONDS * 1000UL);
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
