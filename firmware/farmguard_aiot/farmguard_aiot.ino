/*
  FarmGuard-AIoT
  ESP32 mock-mode firmware starter sketch

  This version is intentionally hardware-light:
  - It simulates sensor values
  - It runs the edge control logic locally
  - It prints JSON telemetry to Serial
  - It leaves clear placeholders for real sensors and networking later
*/

#include <Arduino.h>
#include <math.h>

// -----------------------------
// Firmware identity and timing
// -----------------------------
const char *FIRMWARE_VERSION = "0.1.0-mock";
const unsigned long SENSOR_INTERVAL_MS = 2000;
const unsigned long TELEMETRY_INTERVAL_MS = 2000;
const unsigned long PUMP_RUN_DURATION_MS = 5000;

// -----------------------------
// Control thresholds
// -----------------------------
const float SOIL_DRY_THRESHOLD_PERCENT = 35.0;
const float WATER_MIN_THRESHOLD_PERCENT = 20.0;
const float HEAT_STRESS_TEMP_C = 35.0;
const float HEAT_STRESS_HUMIDITY_PERCENT = 40.0;

// -----------------------------
// Runtime state
// -----------------------------
String deviceId = "";
unsigned long lastSensorReadMs = 0;
unsigned long lastTelemetryMs = 0;
unsigned long pumpStartedMs = 0;
bool pumpOn = false;

struct SensorReadings {
  float temperatureC;
  float humidityPercent;
  float soilMoisturePercent;
  float waterLevelPercent;
  float lightPercent;
};

SensorReadings readings = {0, 0, 0, 0, 0};

enum EdgeState {
  EDGE_NORMAL,
  EDGE_IRRIGATION_ACTIVE,
  EDGE_LOW_WATER,
  EDGE_HEAT_STRESS,
  EDGE_SENSOR_FAULT
};

EdgeState edgeState = EDGE_NORMAL;
String errorCode = "NONE";

// -----------------------------
// Setup helpers
// -----------------------------
String buildDeviceId() {
  uint64_t chipId = ESP.getEfuseMac();
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "farmguard-%04X%08X",
           (uint16_t)(chipId >> 32), (uint32_t)chipId);
  return String(buffer);
}

void printBootLog() {
  Serial.println();
  Serial.println("================================");
  Serial.println(" FarmGuard-AIoT Boot");
  Serial.println("================================");
  Serial.print("Firmware version : ");
  Serial.println(FIRMWARE_VERSION);
  Serial.print("Device ID        : ");
  Serial.println(deviceId);
  Serial.println("Sensor mode      : MOCK");
  Serial.println("Network mode     : PLACEHOLDER");
  Serial.println("Actuator mode    : SIMULATED PUMP");
  Serial.println("Status           : READY");
  Serial.println("================================");
}

// -----------------------------
// Future networking placeholders
// -----------------------------
void connectWiFiPlaceholder() {
  // Later: read credentials securely and connect to WiFi here.
}

void publishTelemetryMqttPlaceholder(const String &payload) {
  // Later: publish telemetry to an MQTT topic such as farmguard/telemetry.
}

void sendTelemetryRestPlaceholder(const String &payload) {
  // Later: POST telemetry JSON to a REST endpoint.
}

void handleRemoteCommandsPlaceholder() {
  // Later: receive commands such as manual pump override or threshold updates.
}

// -----------------------------
// Mock sensor section
// Replace these bodies with real sensor reads later.
// -----------------------------
float readTemperatureC() {
  // Later: read from DHT22 or another real temperature sensor.
  return 27.0 + 10.0 * sin(millis() / 18000.0);
}

float readHumidityPercent() {
  // Later: read from DHT22 or another real humidity sensor.
  return 55.0 + 20.0 * sin(millis() / 23000.0 + 1.2);
}

float readSoilMoisturePercent() {
  // Later: read ADC value and convert calibrated raw range to 0-100%.
  return 50.0 - 25.0 * sin(millis() / 26000.0 + 0.7);
}

float readWaterLevelPercent() {
  // Later: read tank sensor and convert to 0-100%.
  return 45.0 + 30.0 * sin(millis() / 31000.0 + 2.0);
}

float readLightPercent() {
  // Later: read LDR/light sensor and convert to 0-100%.
  return 60.0 + 35.0 * sin(millis() / 14000.0 + 0.4);
}

void readSensors() {
  readings.temperatureC = readTemperatureC();
  readings.humidityPercent = readHumidityPercent();
  readings.soilMoisturePercent = readSoilMoisturePercent();
  readings.waterLevelPercent = readWaterLevelPercent();
  readings.lightPercent = readLightPercent();
}

// -----------------------------
// Validation and safety logic
// -----------------------------
bool isReadingPossible() {
  bool temperatureOk = readings.temperatureC >= -20.0 && readings.temperatureC <= 80.0;
  bool humidityOk = readings.humidityPercent >= 0.0 && readings.humidityPercent <= 100.0;
  bool soilOk = readings.soilMoisturePercent >= 0.0 && readings.soilMoisturePercent <= 100.0;
  bool waterOk = readings.waterLevelPercent >= 0.0 && readings.waterLevelPercent <= 100.0;
  bool lightOk = readings.lightPercent >= 0.0 && readings.lightPercent <= 100.0;

  return temperatureOk && humidityOk && soilOk && waterOk && lightOk;
}

void setPump(bool shouldTurnOn) {
  pumpOn = shouldTurnOn;
}

void updateControlLogic() {
  // Sensor fault is the highest-priority safety condition.
  if (!isReadingPossible()) {
    setPump(false);
    edgeState = EDGE_SENSOR_FAULT;
    errorCode = "SENSOR_FAULT";
    return;
  }

  bool heatStressDetected = readings.temperatureC > HEAT_STRESS_TEMP_C &&
                            readings.humidityPercent < HEAT_STRESS_HUMIDITY_PERCENT;

  // Low water also has priority because the pump must not run dry.
  if (readings.waterLevelPercent < WATER_MIN_THRESHOLD_PERCENT) {
    setPump(false);
    edgeState = EDGE_LOW_WATER;
    errorCode = "LOW_WATER";
    return;
  }

  // Stop an active pump cycle after the configured five-second run.
  if (pumpOn && millis() - pumpStartedMs >= PUMP_RUN_DURATION_MS) {
    setPump(false);
  }

  // Start a new irrigation cycle only when soil is dry and no cycle is active.
  if (!pumpOn && readings.soilMoisturePercent < SOIL_DRY_THRESHOLD_PERCENT) {
    setPump(true);
    pumpStartedMs = millis();
    edgeState = EDGE_IRRIGATION_ACTIVE;
    errorCode = heatStressDetected ? "HEAT_STRESS" : "NONE";
    return;
  }

  // Keep irrigation state while the timed cycle is still running.
  if (pumpOn) {
    edgeState = EDGE_IRRIGATION_ACTIVE;
    errorCode = heatStressDetected ? "HEAT_STRESS" : "NONE";
    return;
  }

  // Environmental warning when the air is hot and dry.
  if (heatStressDetected) {
    edgeState = EDGE_HEAT_STRESS;
    errorCode = "HEAT_STRESS";
    return;
  }

  edgeState = EDGE_NORMAL;
  errorCode = "NONE";
}

// -----------------------------
// Telemetry formatting
// -----------------------------
const char *edgeStateToString(EdgeState state) {
  switch (state) {
    case EDGE_IRRIGATION_ACTIVE:
      return "IRRIGATION_ACTIVE";
    case EDGE_LOW_WATER:
      return "LOW_WATER";
    case EDGE_HEAT_STRESS:
      return "HEAT_STRESS";
    case EDGE_SENSOR_FAULT:
      return "SENSOR_FAULT";
    case EDGE_NORMAL:
    default:
      return "NORMAL";
  }
}

String buildTelemetryJson() {
  // millis() is used as a mock timestamp until RTC/NTP time is added.
  String payload = "{";
  payload += "\"device_id\":\"" + deviceId + "\",";
  payload += "\"timestamp\":" + String(millis()) + ",";
  payload += "\"firmware_version\":\"" + String(FIRMWARE_VERSION) + "\",";
  payload += "\"temperature_c\":" + String(readings.temperatureC, 2) + ",";
  payload += "\"humidity_percent\":" + String(readings.humidityPercent, 2) + ",";
  payload += "\"soil_moisture_percent\":" + String(readings.soilMoisturePercent, 2) + ",";
  payload += "\"water_level_percent\":" + String(readings.waterLevelPercent, 2) + ",";
  payload += "\"light_percent\":" + String(readings.lightPercent, 2) + ",";
  payload += "\"pump_status\":\"" + String(pumpOn ? "ON" : "OFF") + "\",";
  payload += "\"edge_state\":\"" + String(edgeStateToString(edgeState)) + "\",";
  payload += "\"error_code\":\"" + errorCode + "\"";
  payload += "}";
  return payload;
}

void publishTelemetry() {
  String payload = buildTelemetryJson();
  Serial.println(payload);

  // Future network paths can reuse the exact same payload contract.
  publishTelemetryMqttPlaceholder(payload);
  sendTelemetryRestPlaceholder(payload);
}

// -----------------------------
// Arduino lifecycle
// -----------------------------
void setup() {
  Serial.begin(115200);
  deviceId = buildDeviceId();

  printBootLog();
  connectWiFiPlaceholder();

  readSensors();
  updateControlLogic();
}

void loop() {
  unsigned long now = millis();

  handleRemoteCommandsPlaceholder();

  if (now - lastSensorReadMs >= SENSOR_INTERVAL_MS) {
    lastSensorReadMs = now;
    readSensors();
    updateControlLogic();
  }

  if (now - lastTelemetryMs >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryMs = now;
    publishTelemetry();
  }
}
