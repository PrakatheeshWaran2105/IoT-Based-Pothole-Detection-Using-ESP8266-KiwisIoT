
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi credentials
const char* WIFI_SSID = "wifiname";
const char* WIFI_PASSWORD = "wifipassword";

// KiwisIoT Dashboard Topic ID
const char* DASHBOARD_TOPIC_ID = "dash_ID";

// Tank 1 pins
#define TANK1_TRIG D1
#define TANK1_ECHO D2

// Tank 2 pins
#define TANK2_TRIG D5
#define TANK2_ECHO D6

// Buzzer pin
#define BUZZER_PIN D7

// Change according to your actual tank heights
const float TANK1_HEIGHT = 100.0;
const float TANK2_HEIGHT = 100.0;

// Alert thresholds
const float LOW_LEVEL = 20.0;
const float FULL_LEVEL = 90.0;

const unsigned long SEND_INTERVAL = 3000;

unsigned long previousSend = 0;

KiwisIoT kiwisiot(
  WIFI_SSID,
  WIFI_PASSWORD,
  DASHBOARD_TOPIC_ID
);

// Measure distance using ultrasonic sensor
float readDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(
    echoPin,
    HIGH,
    30000UL
  );

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// Calculate tank water level percentage
float calculateLevel(float distance, float tankHeight) {

  if (distance < 0) {
    return -1;
  }

  float level = ((tankHeight - distance) / tankHeight) * 100.0;

  level = constrain(level, 0, 100);

  return level;
}

// Tank status
// 0 = Normal
// 1 = Low
// 2 = Nearly Full
// -1 = Sensor Error

int getTankStatus(float level) {

  if (level < 0) {
    return -1;
  }

  if (level <= LOW_LEVEL) {
    return 1;
  }

  if (level >= FULL_LEVEL) {
    return 2;
  }

  return 0;
}

void setup() {

  Serial.begin(115200);

  pinMode(TANK1_TRIG, OUTPUT);
  pinMode(TANK1_ECHO, INPUT);

  pinMode(TANK2_TRIG, OUTPUT);
  pinMode(TANK2_ECHO, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TANK1_TRIG, LOW);
  digitalWrite(TANK2_TRIG, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();
  Serial.println("SMART COLLEGE WATER MANAGEMENT");

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("System Started!");
}

void loop() {

  kiwisiot.run();

  // Read Tank 1
  float distance1 = readDistance(
    TANK1_TRIG,
    TANK1_ECHO
  );

  delay(100);

  // Read Tank 2
  float distance2 = readDistance(
    TANK2_TRIG,
    TANK2_ECHO
  );

  // Calculate water levels
  float level1 = calculateLevel(
    distance1,
    TANK1_HEIGHT
  );

  float level2 = calculateLevel(
    distance2,
    TANK2_HEIGHT
  );

  // Determine tank status
  int status1 = getTankStatus(level1);
  int status2 = getTankStatus(level2);

  // Buzzer alert
  bool alert =
    (status1 == 1 || status1 == 2 ||
     status2 == 1 || status2 == 2);

  digitalWrite(
    BUZZER_PIN,
    alert ? HIGH : LOW
  );

  // Send data every 3 seconds
  if (millis() - previousSend >= SEND_INTERVAL) {

    previousSend = millis();

    Serial.println();
    Serial.println("===== COLLEGE WATER MONITOR =====");

    Serial.println("--- TANK 1 ---");

    Serial.print("Distance: ");
    Serial.print(distance1);
    Serial.println(" cm");

    Serial.print("Water Level: ");
    Serial.print(level1);
    Serial.println(" %");

    Serial.print("Tank Status: ");
    Serial.println(status1);

    Serial.println("--- TANK 2 ---");

    Serial.print("Distance: ");
    Serial.print(distance2);
    Serial.println(" cm");

    Serial.print("Water Level: ");
    Serial.print(level2);
    Serial.println(" %");

    Serial.print("Tank Status: ");
    Serial.println(status2);

    Serial.println("===============================");

    // KiwisIoT data transmission
    kiwisiot.send("0", String(level1, 1));
    kiwisiot.send("1", String(distance1, 1));

    kiwisiot.send("2", String(level2, 1));
    kiwisiot.send("3", String(distance2, 1));

    kiwisiot.send("4", String(status1));
    kiwisiot.send("5", String(status2));
  }

  delay(100);
}
