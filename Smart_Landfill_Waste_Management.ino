
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <math.h>

// ==================================================
// WIFI SETTINGS
// ==================================================

const char* WIFI_SSID = "Your_wifi_username";
const char* WIFI_PASSWORD = "Your_Password";

// ==================================================
// PIN CONFIGURATION - ESP32 WROOM 32
// ==================================================

#define MQ2_PIN       34
#define DHT_PIN       4
#define DHT_TYPE      DHT22

#define GREEN_LED     26
#define RED_LED       27
#define BUZZER_PIN    25

#define LCD_SDA       21
#define LCD_SCL       22

// ==================================================
// CONFIGURATION
// ==================================================

const int LCD_ADDRESS = 0x27;

const unsigned long SENSOR_INTERVAL = 2000;
const unsigned long LCD_INTERVAL = 3000;
const unsigned long WIFI_RETRY_INTERVAL = 10000;

// Demonstration-only thresholds.
// Not validated gas or evacuation limits.

const int MQ2_DEMO_THRESHOLD = 1800;
const float TEMP_DEMO_THRESHOLD = 50.0;

// ==================================================
// OBJECTS
// ==================================================

DHT dht(DHT_PIN, DHT_TYPE);

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

WebServer server(80);

// ==================================================
// SENSOR VARIABLES
// ==================================================

float temperature = NAN;
float humidity = NAN;

int mq2Value = 0;

bool dhtValid = false;
bool sensorAlert = false;

bool wifiConnected = false;

String alertReason = "No demonstration threshold exceeded";

// ==================================================
// HISTORY STORAGE
// ==================================================

const int HISTORY_SIZE = 60;

struct SensorRecord {

  unsigned long elapsedSeconds;

  float temperature;
  float humidity;

  int mq2;

  bool dhtValid;

};

SensorRecord history[HISTORY_SIZE];

int historyIndex = 0;
int historyCount = 0;

// ==================================================
// TIMERS
// ==================================================

unsigned long startTime = 0;

unsigned long lastSensorRead = 0;
unsigned long lastLCDUpdate = 0;
unsigned long lastWiFiAttempt = 0;

int lcdPage = 0;

// ==================================================
// DASHBOARD
// ==================================================

const char dashboard[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">

<head>

<meta charset="UTF-8">

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>Smart Landfill Monitor</title>

<style>

* {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

body {
  background: #101827;
  color: #f1f5f9;
  font-family: Arial, sans-serif;
}

header {
  background: #17243a;
  padding: 22px;
  border-bottom: 1px solid #293950;
}

.container {
  max-width: 1200px;
  margin: auto;
}

.header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  flex-wrap: wrap;
  gap: 15px;
}

.logo {
  font-size: 22px;
  font-weight: bold;
}

.logo span {
  color: #34d399;
}

.subtitle {
  color: #94a3b8;
  font-size: 13px;
  margin-top: 7px;
}

.connection {
  background: #123c32;
  color: #6ee7b7;
  padding: 10px 15px;
  border-radius: 20px;
  font-size: 13px;
}

main {
  max-width: 1200px;
  margin: auto;
  padding: 25px 18px;
}

.section-title {
  margin: 28px 0 15px;
  font-size: 19px;
}

.alert {
  display: none;
  background: #552020;
  border: 1px solid #ef4444;
  padding: 20px;
  border-radius: 12px;
  margin-bottom: 20px;
}

.alert h2 {
  color: #fca5a5;
  margin-bottom: 8px;
}

.alert p {
  color: #fecaca;
  line-height: 1.6;
}

.cards {
  display: grid;
  grid-template-columns:
    repeat(auto-fit, minmax(210px, 1fr));
  gap: 16px;
}

.card {
  background: #1b293e;
  padding: 22px;
  border: 1px solid #293950;
  border-radius: 14px;
}

.label {
  color: #94a3b8;
  font-size: 14px;
}

.value {
  font-size: 32px;
  font-weight: bold;
  margin: 16px 0 8px;
}

.note {
  color: #94a3b8;
  font-size: 12px;
}

.green {
  color: #34d399;
}

.red {
  color: #f87171;
}

.orange {
  color: #fbbf24;
}

.panel {
  background: #1b293e;
  padding: 22px;
  border: 1px solid #293950;
  border-radius: 14px;
}

.status-row {
  display: flex;
  justify-content: space-between;
  gap: 12px;
  padding: 14px 0;
  border-bottom: 1px solid #344256;
}

.status-row:last-child {
  border: none;
}

.chart {
  background: #1b293e;
  padding: 20px;
  border: 1px solid #293950;
  border-radius: 14px;
}

canvas {
  width: 100%;
  height: 280px;
  display: block;
}

.table-wrap {
  overflow-x: auto;
  background: #1b293e;
  border-radius: 14px;
}

table {
  width: 100%;
  min-width: 650px;
  border-collapse: collapse;
}

td, th {
  text-align: left;
  padding: 14px;
  border-bottom: 1px solid #344256;
  font-size: 13px;
}

th {
  color: #94a3b8;
}

button {
  background: #059669;
  color: white;
  padding: 12px 18px;
  border: none;
  border-radius: 8px;
  cursor: pointer;
  margin: 15px 0;
}

button:hover {
  background: #047857;
}

footer {
  text-align: center;
  color: #64748b;
  padding: 30px 15px;
  font-size: 12px;
}

.small {
  color: #94a3b8;
  font-size: 12px;
  line-height: 1.6;
  margin-top: 12px;
}

@media(max-width:600px) {

  main {
    padding: 18px 12px;
  }

  .value {
    font-size: 27px;
  }

}

</style>

</head>

<body>

<header>

  <div class="container header">

    <div>

      <div class="logo">
        <span>●</span> SMART LANDFILL
      </div>

      <div class="subtitle">
        Environmental Monitoring Dashboard
      </div>

    </div>

    <div class="connection" id="connection">
      Connecting...
    </div>

  </div>

</header>

<main>

  <div class="alert" id="alertBox">

    <h2>⚠ SENSOR ALERT</h2>

    <p id="alertMessage"></p>

    <p class="small">
      Prototype warning only. This device is not certified
      for gas safety or evacuation decisions.
    </p>

  </div>

  <h2 class="section-title">Live Sensor Readings</h2>

  <div class="cards">

    <div class="card">

      <div class="label">Temperature</div>

      <div class="value" id="temperature">-- °C</div>

      <div class="note">DHT22 sensor</div>

    </div>

    <div class="card">

      <div class="label">Humidity</div>

      <div class="value" id="humidity">-- %</div>

      <div class="note">Relative humidity</div>

    </div>

    <div class="card">

      <div class="label">MQ-2 Response</div>

      <div class="value" id="mq2">--</div>

      <div class="note">Raw ADC reading</div>

    </div>

    <div class="card">

      <div class="label">System Status</div>

      <div class="value green" id="status">NORMAL</div>

      <div class="note">Prototype threshold status</div>

    </div>

  </div>

  <h2 class="section-title">System Overview</h2>

  <div class="panel">

    <div class="status-row">
      <span>DHT22</span>
      <strong id="dhtStatus">Checking</strong>
    </div>

    <div class="status-row">
      <span>MQ-2</span>
      <strong id="gasStatus">Reading</strong>
    </div>

    <div class="status-row">
      <span>Warning indicators</span>
      <strong id="indicatorStatus">Normal</strong>
    </div>

    <div class="status-row">
      <span>Uptime</span>
      <strong id="uptime">--</strong>
    </div>

    <div class="status-row">
      <span>Recorded samples</span>
      <strong id="samples">0</strong>
    </div>

  </div>

  <h2 class="section-title">MQ-2 Reading History</h2>

  <div class="chart">

    <canvas id="chart"></canvas>

    <div class="small">
      Historical raw ADC response. This is not gas concentration.
    </div>

  </div>

  <h2 class="section-title">Recorded Sensor Data</h2>

  <button onclick="downloadCSV()">
    Download CSV Report
  </button>

  <div class="table-wrap">

    <table>

      <thead>

        <tr>
          <th>Elapsed Time</th>
          <th>Temperature</th>
          <th>Humidity</th>
          <th>MQ-2 ADC</th>
        </tr>

      </thead>

      <tbody id="historyTable">

        <tr>
          <td colspan="4">Waiting for data...</td>
        </tr>

      </tbody>

    </table>

  </div>

  <p class="small">
    The ESP32 retains the latest 60 samples in RAM.
    Restarting or powering off the device clears this history.
  </p>

</main>

<footer>
  SMART LANDFILL GAS MONITORING SYSTEM<br>
  ESP32 Local Web Server
</footer>

<script>

let historyData = [];

function uptime(seconds) {

  let h = Math.floor(seconds / 3600);

  let m = Math.floor((seconds % 3600) / 60);

  let s = seconds % 60;

  return h + "h " + m + "m " + s + "s";

}

async function updateDashboard() {

  try {

    const response = await fetch("/api/data");

    if (!response.ok) throw new Error();

    const d = await response.json();

    document.getElementById("connection").textContent =
      "● ESP32 ONLINE";

    document.getElementById("temperature").textContent =
      d.dhtValid ? d.temperature.toFixed(1) + " °C" : "-- °C";

    document.getElementById("humidity").textContent =
      d.dhtValid ? d.humidity.toFixed(1) + " %" : "-- %";

    document.getElementById("mq2").textContent = d.mq2;

    document.getElementById("uptime").textContent =
      uptime(d.uptime);

    document.getElementById("samples").textContent =
      d.samples;

    document.getElementById("dhtStatus").textContent =
      d.dhtValid ? "Connected" : "Sensor error";

    document.getElementById("dhtStatus").className =
      d.dhtValid ? "green" : "red";

    document.getElementById("gasStatus").textContent =
      "Reading available";

    document.getElementById("status").textContent =
      d.alert ? "SENSOR ALERT" : "NORMAL";

    document.getElementById("status").className =
      d.alert ? "value red" : "value green";

    document.getElementById("indicatorStatus").textContent =
      d.alert ? "Warning active" : "Normal";

    document.getElementById("indicatorStatus").className =
      d.alert ? "red" : "green";

    document.getElementById("alertBox").style.display =
      d.alert ? "block" : "none";

    document.getElementById("alertMessage").textContent =
      d.alertReason;

    await updateHistory();

  } catch(e) {

    document.getElementById("connection").textContent =
      "● ESP32 OFFLINE";

  }

}

async function updateHistory() {

  const response = await fetch("/api/history");

  if (!response.ok) return;

  historyData = await response.json();

  const tbody = document.getElementById("historyTable");

  tbody.innerHTML = "";

  if (historyData.length === 0) {

    tbody.innerHTML =
      "<tr><td colspan='4'>No readings recorded.</td></tr>";

    return;

  }

  [...historyData].reverse().forEach(r => {

    const tr = document.createElement("tr");

    const values = [

      uptime(r.time),

      r.temperature === null ? "--" :
        r.temperature.toFixed(1) + " °C",

      r.humidity === null ? "--" :
        r.humidity.toFixed(1) + " %",

      r.mq2

    ];

    values.forEach(v => {

      const td = document.createElement("td");

      td.textContent = v;

      tr.appendChild(td);

    });

    tbody.appendChild(tr);

  });

  drawChart();

}

function drawChart() {

  const canvas = document.getElementById("chart");

  const ctx = canvas.getContext("2d");

  const width = canvas.clientWidth;

  const height = 280;

  const ratio = window.devicePixelRatio || 1;

  canvas.width = width * ratio;

  canvas.height = height * ratio;

  ctx.setTransform(ratio, 0, 0, ratio, 0, 0);

  ctx.clearRect(0, 0, width, height);

  if (historyData.length < 2) {

    ctx.fillStyle = "#94a3b8";

    ctx.fillText("Waiting for readings...", 15, 30);

    return;

  }

  const values = historyData.map(r => r.mq2);

  const max = Math.max(100, ...values);

  const min = Math.min(0, ...values);

  const left = 45;

  const right = width - 15;

  const top = 20;

  const bottom = height - 35;

  ctx.strokeStyle = "#344256";

  for (let i = 0; i <= 4; i++) {

    let y = top + (bottom - top) * i / 4;

    ctx.beginPath();

    ctx.moveTo(left, y);

    ctx.lineTo(right, y);

    ctx.stroke();

  }

  ctx.strokeStyle = "#34d399";

  ctx.lineWidth = 2;

  ctx.beginPath();

  values.forEach((v, i) => {

    let x = left + i * (right - left) /
      (values.length - 1);

    let y = bottom - ((v - min) / (max - min || 1)) *
      (bottom - top);

    if (i === 0) ctx.moveTo(x, y);

    else ctx.lineTo(x, y);

  });

  ctx.stroke();

  ctx.fillStyle = "#94a3b8";

  ctx.font = "11px Arial";

  ctx.fillText(max, 5, top + 5);

  ctx.fillText(min, 5, bottom);

}

function downloadCSV() {

  if (historyData.length === 0) {

    alert("No readings available.");

    return;

  }

  let csv =
    "Elapsed Time (seconds),Temperature (C),Humidity (%),MQ2 ADC\n";

  historyData.forEach(r => {

    csv += [
      r.time,
      r.temperature ?? "",
      r.humidity ?? "",
      r.mq2
    ].join(",") + "\n";

  });

  const blob = new Blob([csv], {
    type: "text/csv;charset=utf-8;"
  });

  const url = URL.createObjectURL(blob);

  const a = document.createElement("a");

  a.href = url;

  a.download = "landfill_sensor_history.csv";

  a.click();

  URL.revokeObjectURL(url);

}

window.addEventListener("resize", drawChart);

updateDashboard();

setInterval(updateDashboard, 2000);

</script>

</body>
</html>
)rawliteral";

// ==================================================
// RECORD HISTORY
// ==================================================

void recordReading() {

  SensorRecord &r = history[historyIndex];

  r.elapsedSeconds = (millis() - startTime) / 1000;

  r.temperature = temperature;

  r.humidity = humidity;

  r.mq2 = mq2Value;

  r.dhtValid = dhtValid;

  historyIndex = (historyIndex + 1) % HISTORY_SIZE;

  if (historyCount < HISTORY_SIZE) {
    historyCount++;
  }

}

// ==================================================
// ALERT LOGIC
// ==================================================

void checkAlerts() {

  bool gasWarning = mq2Value > MQ2_DEMO_THRESHOLD;

  bool tempWarning =
    dhtValid && temperature > TEMP_DEMO_THRESHOLD;

  sensorAlert = gasWarning || tempWarning;

  alertReason = "";

  if (gasWarning) {
    alertReason += "MQ-2 response threshold exceeded. ";
  }

  if (tempWarning) {
    alertReason += "Temperature threshold exceeded. ";
  }

  if (!sensorAlert) {
    alertReason = "No demonstration threshold exceeded.";
  }

  digitalWrite(GREEN_LED, sensorAlert ? LOW : HIGH);

  digitalWrite(RED_LED, sensorAlert ? HIGH : LOW);

  digitalWrite(BUZZER_PIN, sensorAlert ? HIGH : LOW);

}

// ==================================================
// READ SENSORS
// ==================================================

void readSensors() {

  mq2Value = analogRead(MQ2_PIN);

  float newTemperature = dht.readTemperature();

  float newHumidity = dht.readHumidity();

  dhtValid =
    !isnan(newTemperature) && !isnan(newHumidity);

  if (dhtValid) {

    temperature = newTemperature;

    humidity = newHumidity;

  } else {

    temperature = NAN;

    humidity = NAN;

  }

  checkAlerts();

  recordReading();

  // Sensor readings are now displayed on the LCD
  // and web dashboard instead of the Serial Monitor.

}

// ==================================================
// LCD DISPLAY
// ==================================================

void updateLCD() {

  lcd.clear();

  if (lcdPage == 0) {

    if (dhtValid) {

      lcd.setCursor(0, 0);

      lcd.print("Temp: ");

      lcd.print(temperature, 1);

      lcd.print(" C");

      lcd.setCursor(0, 1);

      lcd.print("Humidity: ");

      lcd.print(humidity, 0);

      lcd.print("%");

    } else {

      lcd.setCursor(0, 0);

      lcd.print("DHT22 ERROR");

      lcd.setCursor(0, 1);

      lcd.print("Check sensor");

    }

  } else {

    lcd.setCursor(0, 0);

    lcd.print("MQ2: ");

    lcd.print(mq2Value);

    lcd.setCursor(0, 1);

    lcd.print(sensorAlert ?
      "SENSOR ALERT!" : "Status: NORMAL");

  }

  lcdPage = 1 - lcdPage;

}

// ==================================================
// API: CURRENT READINGS
// ==================================================

void handleData() {

  String json = "{";

  json += "\"temperature\":";

  json += dhtValid ? String(temperature, 1) : "null";

  json += ",\"humidity\":";

  json += dhtValid ? String(humidity, 1) : "null";

  json += ",\"dhtValid\":";

  json += dhtValid ? "true" : "false";

  json += ",\"mq2\":";

  json += String(mq2Value);

  json += ",\"alert\":";

  json += sensorAlert ? "true" : "false";

  json += ",\"alertReason\":\"";

  json += alertReason;

  json += "\"";

  json += ",\"uptime\":";

  json += String((millis() - startTime) / 1000);

  json += ",\"samples\":";

  json += String(historyCount);

  json += "}";

  server.send(200, "application/json", json);

}

// ==================================================
// API: HISTORY
// ==================================================

void handleHistory() {

  String json = "[";

  for (int i = 0; i < historyCount; i++) {

    int index =
      (historyIndex - historyCount + i + HISTORY_SIZE)
      % HISTORY_SIZE;

    SensorRecord &r = history[index];

    if (i > 0) {
      json += ",";
    }

    json += "{";

    json += "\"time\":";

    json += String(r.elapsedSeconds);

    json += ",\"temperature\":";

    json += r.dhtValid ?
      String(r.temperature, 1) : "null";

    json += ",\"humidity\":";

    json += r.dhtValid ?
      String(r.humidity, 1) : "null";

    json += ",\"mq2\":";

    json += String(r.mq2);

    json += "}";

  }

  json += "]";

  server.send(200, "application/json", json);

}

// ==================================================
// WEB SERVER
// ==================================================

void setupWebServer() {

  server.on("/", HTTP_GET, []() {

    server.send_P(200, "text/html", dashboard);

  });

  server.on("/api/data", HTTP_GET, handleData);

  server.on("/api/history", HTTP_GET, handleHistory);

  server.onNotFound([]() {

    server.send(404, "text/plain", "Page not found");

  });

  server.begin();

  Serial.println("Web server started.");

}

// ==================================================
// WIFI CONNECTION
// ==================================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {

    wifiConnected = true;

    return;

  }

  wifiConnected = false;

  Serial.println("Connecting to WiFi...");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lastWiFiAttempt = millis();

}

// ==================================================
// SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  startTime = millis();

  pinMode(GREEN_LED, OUTPUT);

  pinMode(RED_LED, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(GREEN_LED, LOW);

  digitalWrite(RED_LED, LOW);

  digitalWrite(BUZZER_PIN, LOW);

  analogReadResolution(12);

  Wire.begin(LCD_SDA, LCD_SCL);

  lcd.init();

  lcd.backlight();

  lcd.setCursor(0, 0);

  lcd.print("SMART LANDFILL");

  lcd.setCursor(0, 1);

  lcd.print("Starting...");

  dht.begin();

  WiFi.mode(WIFI_STA);

  connectWiFi();

  unsigned long wifiStart = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - wifiStart < 20000) {

    delay(500);

    Serial.print(".");

  }

  if (WiFi.status() == WL_CONNECTED) {

    wifiConnected = true;

    Serial.println("\nWiFi connected!");

    Serial.print("Dashboard: http://");

    Serial.println(WiFi.localIP());

    setupWebServer();

    lcd.clear();

    lcd.setCursor(0, 0);

    lcd.print("WiFi Connected");

    lcd.setCursor(0, 1);

    lcd.print(WiFi.localIP());

  } else {

    lcd.clear();

    lcd.print("WiFi unavailable");

    Serial.println("\nWiFi unavailable.");

  }

  lastSensorRead = millis();

  lastLCDUpdate = millis();

}

// ==================================================
// MAIN LOOP
// ==================================================

void loop() {

  if (WiFi.status() == WL_CONNECTED) {

    if (!wifiConnected) {

      wifiConnected = true;

      Serial.println("WiFi restored.");

      setupWebServer();

    }

    server.handleClient();

  } else {

    wifiConnected = false;

    if (millis() - lastWiFiAttempt >= WIFI_RETRY_INTERVAL) {

      connectWiFi();

    }

  }

  if (millis() - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = millis();

    readSensors();

  }

  if (millis() - lastLCDUpdate >= LCD_INTERVAL) {

    lastLCDUpdate = millis();

    updateLCD();

  }

}
