
#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// WIFI CONFIGURATION
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// MQTT CONFIGURATION
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "goldenhour/accident";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

// PIN CONFIGURATION
#define SDA_PIN 21
#define SCL_PIN 22
#define BUTTON_PIN 18
#define BUZZER_PIN 25
#define LED_PIN 26

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// MPU6050
Adafruit_MPU6050 mpu;

// CRASH SETTINGS
#define CRASH_THRESHOLD 25.0
#define COUNTDOWN_TIME 10000

bool countdownActive = false;
bool alertSent = false;

unsigned long countdownStart = 0;
unsigned long lastDisplay = 0;

float impactValue = 0;
String severity = "LOW";

float latitude = 13.0827;
float longitude = 80.2707;

// DISPLAY
void showMessage(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 15);
  display.println(line1);
  display.setCursor(0, 35);
  display.println(line2);
  display.display();
}

// WIFI CONNECTION
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin("Wokwi-GUEST", "", 6);

  Serial.println("Connecting to Wokwi WiFi...");

  unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - start < 30000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed!");
    Serial.println(WiFi.status());
  }
}

// MQTT CONNECTION
void connectMQTT() {
  if (mqtt.connected()) return;
  if (WiFi.status() != WL_CONNECTED) return;

  Serial.print("Connecting to HiveMQ...");

  String clientID = "GoldenHour-";
  clientID += String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqtt.connect(clientID.c_str())) {
    Serial.println("MQTT Connected!");
  } else {
    Serial.print("MQTT failed, state: ");
    Serial.println(mqtt.state());
  }
}

// JSON ALERT
void sendAlert() {
  char payload[256];

  snprintf(payload, sizeof(payload),
    "{\"event\":\"CRASH_DETECTED\","
    "\"severity\":\"%s\","
    "\"impact\":%.2f,"
    "\"latitude\":%.6f,"
    "\"longitude\":%.6f,"
    "\"status\":\"EMERGENCY_ALERT\"}",
    severity.c_str(),
    impactValue,
    latitude,
    longitude
  );

  Serial.println("EMERGENCY JSON:");
  Serial.println(payload);

  if (mqtt.connected()) {
    if (mqtt.publish(MQTT_TOPIC, payload)) {
      Serial.println("MQTT publish: OK");
    } else {
      Serial.println("MQTT publish: FAILED");
    }
  } else {
    Serial.println("MQTT not connected. Alert not published.");
  }

  alertSent = true;
}

// SEVERITY
void calculateSeverity() {
  if (impactValue >= 45) {
    severity = "HIGH";
  }
  else if (impactValue >= 32) {
    severity = "MEDIUM";
  }
  else {
    severity = "LOW";
  }
}

// START CRASH
void startCrash() {
  if (countdownActive) return;

  countdownActive = true;
  alertSent = false;
  countdownStart = millis();
  lastDisplay = 0;

  digitalWrite(LED_PIN, HIGH);
  showMessage("CRASH DETECTED!", "Are you OK?");

  Serial.println("Crash detected! Countdown started.");
}

// CANCEL EMERGENCY
void cancelCrash() {
  countdownActive = false;

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  showMessage("ALERT CANCELLED", "Rider is SAFE");

  Serial.println("{\"event\":\"CANCELLED\"}");
  Serial.println("Emergency cancelled.");

  delay(1500);
}

// SETUP
void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true) delay(100);
  }

  showMessage("GoldenHour", "Starting...");

  if (!mpu.begin()) {
    showMessage("MPU6050 ERROR", "Check wiring");
    Serial.println("MPU6050 not found!");
    while (true) delay(100);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setBufferSize(512);

  connectWiFi();
  connectMQTT();

  showMessage("GoldenHour", "System READY");

  Serial.println("GoldenHour Guardian Ready!");
  Serial.println("Type c to simulate crash.");
}

// MAIN LOOP
void loop() {

  // Maintain MQTT connection
  if (WiFi.status() == WL_CONNECTED) {
    if (!mqtt.connected()) {
      static unsigned long lastReconnect = 0;

      if (millis() - lastReconnect > 3000) {
        lastReconnect = millis();
        connectMQTT();
      }
    }

    mqtt.loop();
  }

  // MANUAL CRASH TEST
  if (Serial.available()) {
    char input = Serial.read();

    if (input == 'c' || input == 'C') {
      impactValue = 35.0;
      calculateSeverity();
      startCrash();
    }
  }

  // BUTTON CHECK
  static bool lastButtonState = HIGH;
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    if (countdownActive) {
      cancelCrash();
    }
  }

  lastButtonState = buttonState;

  // MPU6050 DETECTION
  if (!countdownActive) {
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);

    float totalAcceleration = sqrt(
      accel.acceleration.x * accel.acceleration.x +
      accel.acceleration.y * accel.acceleration.y +
      accel.acceleration.z * accel.acceleration.z
    );

    if (totalAcceleration > CRASH_THRESHOLD) {
      impactValue = totalAcceleration;
      calculateSeverity();
      startCrash();
    }
  }

  // COUNTDOWN
  if (countdownActive) {

    unsigned long elapsed = millis() - countdownStart;

    int remaining =
      (COUNTDOWN_TIME - elapsed + 999) / 1000;

    if (millis() - lastDisplay >= 200) {
      lastDisplay = millis();

      display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);

      display.setCursor(10, 5);
      display.println("CRASH DETECTED!");

      display.setTextSize(3);
      display.setCursor(45, 23);
      display.print(remaining);

      display.setTextSize(1);
      display.setCursor(15, 53);
      display.println("Press button to cancel");

      display.display();
    }

    // BUZZER
    if (remaining > 0) {
      if ((millis() / 300) % 2 == 0) {
        tone(BUZZER_PIN, 2000);
      } else {
        noTone(BUZZER_PIN);
      }
    }

    // SEND ALERT
    if (elapsed >= COUNTDOWN_TIME && !alertSent) {

      noTone(BUZZER_PIN);

      calculateSeverity();
      sendAlert();

      showMessage("EMERGENCY SENT", severity);
      digitalWrite(LED_PIN, HIGH);

      countdownActive = false;
    }
  }
}
