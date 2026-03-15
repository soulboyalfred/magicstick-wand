#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <ArduinoJson.h>

#define WIFI_SSID "Your_WiFi_SSID"
#define WIFI_PASSWORD "Your_WiFi_Password"
#define MQTT_SERVER "192.168.1.x"  // Home Assistant IP
#define MQTT_PORT 1883
#define MQTT_TOPIC "magic_wand/gesture"

Adafruit_MPU6050 mpu;
WiFiClient espClient;
PubSubClient client(espClient);

const int SAMPLE_COUNT = 50;
const float GESTURE_THRESHOLD = 1.5;

float sampleX[SAMPLE_COUNT];
float sampleY[SAMPLE_COUNT];
float sampleZ[SAMPLE_COUNT];
int sampleIndex = 0;
bool isRecording = false;

unsigned long lastGestureTime = 0;
const unsigned long GESTURE_COOLDOWN = 1000;

void setup_wifi() {
  delay(10);
  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("MagicWand")) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      delay(5000);
    }
  }
}

void recordGesture() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  if (sampleIndex < SAMPLE_COUNT) {
    sampleX[sampleIndex] = a.acceleration.x;
    sampleY[sampleIndex] = a.acceleration.y;
    sampleZ[sampleIndex] = a.acceleration.z;
    sampleIndex++;
  }
}

float calculateMagnitude(float x, float y, float z) {
  return sqrt(x*x + y*y + z*z);
}

bool isSwipeUp() {
  if (sampleIndex < 10) return false;
  float startY = sampleY[0];
  float endY = sampleY[sampleIndex - 1];
  return (endY - startY) > 8.0;
}

bool isSwipeDown() {
  if (sampleIndex < 10) return false;
  float startY = sampleY[0];
  float endY = sampleY[sampleIndex - 1];
  return (endY - startY) < -8.0;
}

bool isCircle() {
  if (sampleIndex < 15) return false;
  int crossings = 0;
  for (int i = 1; i < sampleIndex; i++) {
    if ((sampleX[i-1] < 0 && sampleX[i] >= 0) || (sampleX[i-1] >= 0 && sampleX[i] < 0)) {
      crossings++;
    }
  }
  return crossings >= 2;
}

bool isZigzag() {
  if (sampleIndex < 15) return false;
  int directionChanges = 0;
  float prevDx = sampleX[1] - sampleX[0];
  for (int i = 2; i < sampleIndex; i++) {
    float dx = sampleX[i] - sampleX[i-1];
    if ((prevDx > 0 && dx < 0) || (prevDx < 0 && dx > 0)) {
      directionChanges++;
    }
    prevDx = dx;
  }
  return directionChanges >= 2;
}

String recognizeGesture() {
  if (isSwipeUp()) return "swipe_up";
  if (isSwipeDown()) return "swipe_down";
  if (isCircle()) return "circle";
  if (isZigzag()) return "zigzag";
  return "none";
}

bool detectGesture(const char* gestureName) {
  float totalMagnitude = 0;
  for (int i = 1; i < sampleIndex; i++) {
    float dx = sampleX[i] - sampleX[i-1];
    float dy = sampleY[i] - sampleY[i-1];
    float dz = sampleZ[i] - sampleZ[i-1];
    totalMagnitude += calculateMagnitude(dx, dy, dz);
  }
  
  float avgMagnitude = totalMagnitude / (sampleIndex - 1);
  Serial.print(gestureName);
  Serial.print(" - Avg Magnitude: ");
  Serial.println(avgMagnitude);
  
  return avgMagnitude > GESTURE_THRESHOLD;
}

void sendCommand(const char* command) {
  if (!client.connected()) {
    reconnect();
  }
  
  DynamicJsonDocument doc(1024);
  doc["gesture"] = command;
  doc["timestamp"] = millis();
  
  String payload;
  serializeJson(doc, payload);
  
  client.publish(MQTT_TOPIC, payload.c_str());
  Serial.print("Sent gesture: ");
  Serial.println(command);
}

void checkMotion() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  float accelMagnitude = calculateMagnitude(a.acceleration.x, a.acceleration.y, a.acceleration.z);
  
  if (accelMagnitude > 15 && !isRecording && (millis() - lastGestureTime > GESTURE_COOLDOWN)) {
    isRecording = true;
    sampleIndex = 0;
    Serial.println("Gesture started!");
  }
  
    if (isRecording) {
    recordGesture();
    
    if (accelMagnitude < 12 && sampleIndex > 10) {
      isRecording = false;
      Serial.println("Gesture ended, analyzing...");
      
      String gesture = recognizeGesture();
      Serial.print("Recognized: ");
      Serial.println(gesture);
      
      if (gesture == "swipe_up") {
        sendCommand("swipe_up");
      } else if (gesture == "swipe_down") {
        sendCommand("swipe_down");
      } else if (gesture == "circle") {
        sendCommand("circle");
      } else if (gesture == "zigzag") {
        sendCommand("zigzag");
      }
      
      lastGestureTime = millis();
      sampleIndex = 0;
    }
    
    if (sampleIndex >= SAMPLE_COUNT) {
      isRecording = false;
      sampleIndex = 0;
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");
  
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);
  
  setup_wifi();
  client.setServer(MQTT_SERVER, MQTT_PORT);
  
  Serial.println("Magic Wand Ready!");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  
  checkMotion();
  delay(10);
}
