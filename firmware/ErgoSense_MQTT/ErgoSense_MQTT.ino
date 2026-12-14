// ErgoSense: posture monitor, MQTT firmware
// Board: Freenove ESP32-WROVER  |  Sensor: MPU6050  |  Needs arduino-esp32 core 3.x
// Library: PubSubClient (Nick O'Leary). See ../README.md for setup steps.

#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>      // Library Manager: "PubSubClient" by Nick O'Leary

// Wi-Fi and broker settings are kept in config.h
// First time: copy config.example.h to config.h and edit the 3 values inside.
#include "config.h"
const int   MQTT_PORT = 1883;
#define DEV "dev01"
#define T(x) "ergosense/" DEV "/" x

// ---------- Pins ----------
const int SDA_PIN = 32, SCL_PIN = 33;
const int BTN = 13, BUZ = 14;
const int LED_ONBOARD = 2;
const int LED_R = 25, LED_G = 26, LED_B = 27;   // RGB module, '-' to GND (camera cable unplugged)

// LEDC channels: RGB uses 0-2, buzzer uses 6 (its own timer)
const int CH_R = 0, CH_G = 1, CH_B = 2, CH_BUZ = 6;
const uint8_t SCALE_R = 64, SCALE_G = 255, SCALE_B = 255;   // brightness balance

// ---------- Colors ----------
struct RGB { uint8_t r, g, b; };
const RGB C_OFF    = {0, 0, 0};
const RGB C_RED    = {255, 0, 0};
const RGB C_GREEN  = {0, 255, 0};
const RGB C_BLUE   = {0, 0, 255};
const RGB C_PURPLE = {255, 0, 255};
const RGB C_AMBER  = {255, 200, 0};
const RGB C_WHITE  = {255, 255, 255};

// ---------- Modes (limits can be changed from the app) ----------
enum Mode { EVERYDAY, FOCUS, SILENT };
const char* MODE_NAME[] = {"EVERYDAY", "FOCUS", "SILENT"};
const RGB MODE_COLOR[] = {C_GREEN, C_BLUE, C_PURPLE};
float MODE_ALERT_DEG[] = {15.0, 10.0, 15.0};
unsigned long MODE_PERSIST_MS[] = {10000, 3000, 10000};
const float HYST_DEG = 3.0;

// ---------- Button timing ----------
const unsigned long LONG_PRESS_MS = 2000;
const unsigned long VERYLONG_PRESS_MS = 6000;
const unsigned long DOUBLE_GAP_MS = 400;
const unsigned long PAUSE_MS = 30000;   // 30 s for testing; use 30UL*60*1000 later

// ---------- Sensor ----------
const uint8_t MPU_ADDR = 0x68;
const float SMOOTH = 0.2;

// ---------- State ----------
Mode mode = EVERYDAY;
bool paused = false, standby = false;
unsigned long pauseUntil = 0;

float gx = 0, gy = 0, gz = 1;
float rx = 0, ry = 0, rz = 1;
bool haveSample = false, bad = false, alertOn = false;
unsigned long badSince = 0, lastSample = 0, lastPrint = 0, lastBlink = 0;
bool ledBlinkOn = false;
int readFailures = 0;

bool btnRaw = HIGH, btnStable = HIGH;
unsigned long btnRawChange = 0, pressStart = 0, lastTapTime = 0;
bool hint2Done = false, hint6Done = false;
int tapCount = 0;

// ---------- MQTT ----------
WiFiClient wifi;
PubSubClient mqtt(wifi);
unsigned long lastMqttTry = 0, lastSummary = 0, lastStat = 0;

// per-minute statistics
unsigned long stTotal = 0, stActive = 0, stGood = 0, stBadMs = 0;
float stTiltSum = 0, stTiltMax = 0;

void pub(const char* topic, const char* payload, bool retain = false) {
  if (mqtt.connected()) mqtt.publish(topic, payload, retain);
}

void publishStatus()  { pub(T("status"), "online", true); }

void publishState() {
  char b[96];
  snprintf(b, sizeof(b), "{\"mode\":\"%s\",\"paused\":%s,\"standby\":%s}",
           MODE_NAME[mode], paused ? "true" : "false", standby ? "true" : "false");
  pub(T("state"), b, true);
}

void publishEvent(const char* ev, const char* extra = "") {
  char b[128];
  snprintf(b, sizeof(b), "{\"event\":\"%s\"%s}", ev, extra);
  pub(T("event"), b);
}

void publishSummary() {
  if (stTotal == 0) return;
  char b[160];
  float avg = stActive ? stTiltSum / stActive : 0;
  int good = stActive ? (int)(100UL * stGood / stActive) : 0;
  int act = (int)(100UL * stActive / stTotal);
  snprintf(b, sizeof(b),
           "{\"mode\":\"%s\",\"tilt_avg\":%.1f,\"tilt_max\":%.1f,\"good_pct\":%d,\"slouch_s\":%lu,\"active_pct\":%d}",
           MODE_NAME[mode], avg, stTiltMax, good, stBadMs / 1000, act);
  pub(T("summary"), b);
  stTotal = stActive = stGood = stBadMs = 0;
  stTiltSum = stTiltMax = 0;
}

// ---------- RGB helpers ----------
void setLED(const RGB &c) {
  ledcWrite(LED_R, (uint16_t)c.r * SCALE_R / 255);
  ledcWrite(LED_G, (uint16_t)c.g * SCALE_G / 255);
  ledcWrite(LED_B, (uint16_t)c.b * SCALE_B / 255);
}

void flashLED(const RGB &c, int n, int onMs = 150, int offMs = 150) {
  for (int i = 0; i < n; i++) {
    setLED(c);     delay(onMs);
    setLED(C_OFF); delay(offMs);
  }
}

void ledSelfTest() {
  Serial.println("LED test: red, green, blue, white");
  flashLED(C_RED, 1, 400, 100);
  flashLED(C_GREEN, 1, 400, 100);
  flashLED(C_BLUE, 1, 400, 100);
  flashLED(C_WHITE, 1, 400, 100);
}

// ---------- Sensor helpers ----------
int16_t read16() {
  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();
  return (int16_t)((hi << 8) | lo);
}

bool readAccel(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (size_t)6, true) != 6) return false;
  ax = read16() / 16384.0f;
  ay = read16() / 16384.0f;
  az = read16() / 16384.0f;
  return true;
}

float magnitude() { return sqrt(gx * gx + gy * gy + gz * gz); }

void calibrate() {
  float n = magnitude();
  if (n < 0.5) return;
  rx = gx / n; ry = gy / n; rz = gz / n;
}

float tiltFromRef() {
  float n = magnitude();
  if (n < 0.5) return 0;
  float d = (gx * rx + gy * ry + gz * rz) / n;
  d = constrain(d, -1.0f, 1.0f);
  return acos(d) * 180.0 / PI;
}

// ---------- Output helpers ----------
void beep(int freq, int ms) {
  ledcWriteTone(BUZ, freq);
  delay(ms);
  ledcWriteTone(BUZ, 0);
}

void feedback(int freq, int ms) {
  if (mode != SILENT) beep(freq, ms);
}

// ---------- Alert reset (reports the end of a running alert) ----------
void resetAlert() {
  if (alertOn) {
    char x[48];
    snprintf(x, sizeof(x), ",\"duration_s\":%lu", (millis() - badSince) / 1000);
    publishEvent("alert_off", x);
  }
  bad = false; alertOn = false;
}

// ---------- Actions ----------
void setMode(Mode m, bool beepLed) {
  mode = m;
  resetAlert();
  Serial.printf(">> MODE: %s (threshold %.0f deg, delay %lu s)\n",
                MODE_NAME[mode], MODE_ALERT_DEG[mode], MODE_PERSIST_MS[mode] / 1000);
  char x[48];
  snprintf(x, sizeof(x), ",\"mode\":\"%s\"", MODE_NAME[mode]);
  publishEvent("mode_change", x);
  publishState();
  if (beepLed) flashLED(MODE_COLOR[mode], mode + 1);
}

void onShortPress() { setMode((Mode)((mode + 1) % 3), true); }

void onDoublePress() {
  paused = !paused;
  resetAlert();
  if (paused) {
    pauseUntil = millis() + PAUSE_MS;
    Serial.printf(">> PAUSED for %lu s (double tap again to cancel)\n", PAUSE_MS / 1000);
    publishEvent("pause_on");
    feedback(700, 100); delay(80); feedback(700, 100);
  } else {
    Serial.println(">> PAUSE CANCELLED");
    publishEvent("pause_off");
    feedback(1200, 100);
  }
  publishState();
}

void onLongPress() {
  calibrate();
  Serial.println(">> CALIBRATED (current posture is now 'upright')");
  publishEvent("calibrated");
  feedback(1500, 80);
  flashLED(C_GREEN, 1, 250, 0);
}

void onVeryLongPress() {
  standby = !standby;
  resetAlert();
  Serial.println(standby ? ">> STANDBY (all outputs off, hold 6 s to wake)" : ">> AWAKE");
  publishEvent(standby ? "standby_on" : "standby_off");
  publishState();
  if (standby) setLED(C_OFF);
  else feedback(1000, 150);
}

void handleButton(unsigned long now) {
  bool raw = digitalRead(BTN);
  if (raw != btnRaw) { btnRaw = raw; btnRawChange = now; }

  if (now - btnRawChange > 30 && raw != btnStable) {
    btnStable = raw;
    if (btnStable == LOW) {
      pressStart = now; hint2Done = false; hint6Done = false;
    } else {
      unsigned long held = now - pressStart;
      if (held >= VERYLONG_PRESS_MS) onVeryLongPress();
      else if (held >= LONG_PRESS_MS) onLongPress();
      else { tapCount++; lastTapTime = now; }
    }
  }

  if (btnStable == LOW) {
    unsigned long held = now - pressStart;
    if (!hint2Done && held >= LONG_PRESS_MS) { hint2Done = true; feedback(1200, 60); }
    if (!hint6Done && held >= VERYLONG_PRESS_MS) { hint6Done = true; feedback(600, 150); }
  }

  if (tapCount > 0 && btnStable == HIGH && now - lastTapTime > DOUBLE_GAP_MS) {
    if (tapCount == 1) onShortPress(); else onDoublePress();
    tapCount = 0;
  }
}

// ---------- Commands from the app ----------
void onMessage(char* topic, byte* payload, unsigned int len) {
  String t = String(topic);
  String v;
  for (unsigned int i = 0; i < len; i++) v += (char)payload[i];
  v.trim();
  Serial.printf("<< %s = %s\n", topic, v.c_str());

  if (t.endsWith("/cmd/mode")) {
    v.toUpperCase();
    for (int m = 0; m < 3; m++) if (v == MODE_NAME[m]) { setMode((Mode)m, true); return; }
  } else if (t.endsWith("/cmd/limit_everyday")) {
    MODE_ALERT_DEG[EVERYDAY] = constrain(v.toFloat(), 5.0f, 40.0f);
    MODE_ALERT_DEG[SILENT] = MODE_ALERT_DEG[EVERYDAY];   // silent shares the everyday limit
  } else if (t.endsWith("/cmd/limit_focus")) {
    MODE_ALERT_DEG[FOCUS] = constrain(v.toFloat(), 5.0f, 40.0f);
  } else if (t.endsWith("/cmd/delay_everyday")) {
    MODE_PERSIST_MS[EVERYDAY] = (unsigned long)constrain(v.toInt(), 1, 60) * 1000UL;
    MODE_PERSIST_MS[SILENT] = MODE_PERSIST_MS[EVERYDAY];
  } else if (t.endsWith("/cmd/delay_focus")) {
    MODE_PERSIST_MS[FOCUS] = (unsigned long)constrain(v.toInt(), 1, 60) * 1000UL;
  }
}

// ---------- Network (never blocks for long) ----------
void maintainMqtt(unsigned long now) {
  if (mqtt.connected()) return;
  if (WiFi.status() != WL_CONNECTED) return;           // Wi-Fi retries by itself
  if (now - lastMqttTry < 10000 && lastMqttTry != 0) return;
  lastMqttTry = now;
  String id = "ergosense-" DEV "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  // last will: the broker publishes "offline" if the device disappears
  if (mqtt.connect(id.c_str(), NULL, NULL, T("status"), 1, true, "offline")) {
    Serial.println("MQTT connected");
    mqtt.subscribe(T("cmd/#"));
    publishStatus();
    publishState();
  } else {
    Serial.printf("MQTT failed, rc=%d\n", mqtt.state());
  }
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  delay(1500);
  pinMode(BTN, INPUT_PULLUP);
  pinMode(LED_ONBOARD, OUTPUT);

  ledcAttachChannel(LED_R, 5000, 8, CH_R);
  ledcAttachChannel(LED_G, 5000, 8, CH_G);
  ledcAttachChannel(LED_B, 5000, 8, CH_B);
  ledcAttachChannel(BUZ, 2000, 8, CH_BUZ);
  setLED(C_OFF);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0);
  byte err = Wire.endTransmission();
  Serial.println(err == 0 ? "MPU6050 initialized" : "MPU6050 communication error!");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);                    // connects in the background
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
  mqtt.setBufferSize(512);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(2);

  ledSelfTest();
  beep(1000, 150);
  unsigned long t0 = millis();
  while (millis() - t0 < 600) {
    float ax, ay, az;
    if (readAccel(ax, ay, az)) {
      if (!haveSample) { gx = ax; gy = ay; gz = az; haveSample = true; }
      else { gx += SMOOTH * (ax - gx); gy += SMOOTH * (ay - gy); gz += SMOOTH * (az - gz); }
    }
    delay(20);
  }
  calibrate();
  lastSummary = millis();
  Serial.println("Ready. Tap = mode | double tap = pause | hold 2 s = calibrate | hold 6 s = standby");
}

// ---------- Loop ----------
void loop() {
  unsigned long now = millis();

  maintainMqtt(now);
  mqtt.loop();

  if (paused && now >= pauseUntil) {
    paused = false;
    Serial.println(">> PAUSE ENDED");
    publishEvent("pause_off");
    publishState();
    feedback(1200, 100);
  }

  handleButton(now);

  if (now - lastSample >= 20) {
    lastSample = now;
    float ax, ay, az;
    if (readAccel(ax, ay, az)) {
      readFailures = 0;
      gx += SMOOTH * (ax - gx); gy += SMOOTH * (ay - gy); gz += SMOOTH * (az - gz);
    } else if (++readFailures % 50 == 1) {
      Serial.println("SENSOR READ FAILED (check wiring)");
    }
  }

  // alert logic
  float alertDeg = MODE_ALERT_DEG[mode];
  float clearDeg = alertDeg - HYST_DEG;
  unsigned long persist = MODE_PERSIST_MS[mode];
  bool active = !paused && !standby;
  float tilt = tiltFromRef();

  if (!active) {
    bad = false; alertOn = false;
  } else {
    if (!bad && tilt > alertDeg) { bad = true; badSince = now; }
    else if (bad && tilt < clearDeg) {
      Serial.println("ALERT OFF");
      resetAlert();
    }
    if (bad && !alertOn && now - badSince >= persist) {
      alertOn = true;
      Serial.println(mode == SILENT ? "ALERT (silent mode: logged only)" : "ALERT ON");
      char x[32];
      snprintf(x, sizeof(x), ",\"tilt\":%.1f", tilt);
      publishEvent("alert_on", x);
    }
  }

  // statistics for the per-minute summary (20 ms steps)
  if (now - lastStat >= 20) {
    unsigned long dt = now - lastStat;
    lastStat = now;
    stTotal++;
    if (active) {
      stActive++;
      stTiltSum += tilt;
      if (tilt > stTiltMax) stTiltMax = tilt;
      if (tilt <= alertDeg) stGood++;
      if (alertOn) stBadMs += dt;
    }
  }
  if (now - lastSummary >= 60000) {
    lastSummary = now;
    publishSummary();
  }

  // outputs
  digitalWrite(LED_ONBOARD, bad && mode != SILENT);
  bool buzzNow = alertOn && mode != SILENT && ((now % 600) < 150);
  ledcWriteTone(BUZ, buzzNow ? 2000 : 0);

  RGB onColor = alertOn ? C_RED : (paused ? C_AMBER : MODE_COLOR[mode]);
  unsigned long blinkEvery = alertOn ? 100 : (paused ? 1000 : 500);
  if (standby) {
    setLED(C_OFF);
  } else {
    if (now - lastBlink >= blinkEvery) {
      lastBlink = now;
      ledBlinkOn = !ledBlinkOn;
    }
    setLED(ledBlinkOn ? onColor : C_OFF);
  }

  // status line, 4 times per second
  if (now - lastPrint >= 250) {
    lastPrint = now;
    Serial.printf("[%s%s%s] tilt=%.1f deg | alert>%.0f deg for %lu s | bad=%d alert=%d mqtt=%d\n",
                  MODE_NAME[mode], paused ? " PAUSED" : "", standby ? " STANDBY" : "",
                  tilt, alertDeg, persist / 1000, bad, alertOn, mqtt.connected());
  }
}
