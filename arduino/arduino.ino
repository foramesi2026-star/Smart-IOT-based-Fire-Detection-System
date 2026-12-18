#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// ================= WIFI DETAILS =================

const char* ssid ="Redmi Note 13 5G";
const char* password = "12345678";

// ================= CIRCUIT DIGEST =================

const char* apiKey = "cd_for_031126_K8WBh1";

const char* phoneNumber = "919173412652";

const char* templateID = "threshold_violation_alert";

const char* serverURL =
  "https://www.circuitdigest.cloud/api/v1/whatsapp/send";

// ================= SERIAL CONNECTION =================

// Arduino D11 TX -> ESP32 GPIO16 RX2
#define RXD2 16
#define TXD2 17

// ================= ALERT SETTINGS =================

const unsigned long alertCooldown = 30000;

unsigned long lastAlert[3] = {0, 0, 0};

bool alertSent[3] = {false, false, false};

unsigned long lastWiFiAttempt = 0;

String receivedData = "";

// ================= WIFI CONNECTION =================

void connectWiFi() {

  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("WiFi connection failed.");

  }
}

// ================= SEND WHATSAPP =================

bool sendWhatsApp(
  int room,
  float temperature,
  float humidity,
  int smoke
) {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi not connected.");

    return false;
  }

  WiFiClientSecure client;

  // Initial testing only.
  // Use certificate verification for deployment.
  client.setInsecure();

  HTTPClient https;

  if (!https.begin(client, serverURL)) {

    Serial.println("HTTPS connection failed.");

    return false;
  }

  https.setTimeout(15000);

  https.addHeader("Content-Type", "application/json");

  https.addHeader("Authorization", apiKey);

  String location = "Room " + String(room);

  String readings =
    "Smoke: " + String(smoke) +
    ", Temp: " + String(temperature, 1) + " C" +
    ", Humidity: " + String(humidity, 1) + " %";

  String jsonData = "{";

  jsonData += "\"phone_number\":\"";
  jsonData += phoneNumber;
  jsonData += "\",";

  jsonData += "\"template_id\":\"";
  jsonData += templateID;
  jsonData += "\",";

  jsonData += "\"variables\":{";

  jsonData += "\"device_name\":\"Arduino Fire Detection\",";

  jsonData += "\"parameter\":\"Fire Alert\",";

  jsonData += "\"measured_value\":\"";
  jsonData += readings;
  jsonData += "\",";

  jsonData += "\"limit\":\"100\",";

  jsonData += "\"location\":\"";
  jsonData += location;
  jsonData += "\"";

  jsonData += "}}";

  Serial.println("Sending WhatsApp notification...");

  int responseCode = https.POST(jsonData);

  Serial.print("HTTP Response Code: ");
  Serial.println(responseCode);

  bool success = false;

  if (responseCode > 0) {

    String response = https.getString();

    Serial.println("Server Response:");
    Serial.println(response);

    success =
      (responseCode >= 200 && responseCode < 300);

  } else {

    Serial.println(https.errorToString(responseCode));

  }

  https.end();

  return success;
}

// ================= PROCESS ARDUINO MESSAGE =================

void processData(String data) {

  data.trim();

  Serial.print("Received: ");
  Serial.println(data);

  int room;
  float temperature;
  float humidity;
  int smoke;

  // Expected format:
  // FIRE,1,32.1,40.5,250

  int fields = sscanf(
    data.c_str(),
    "FIRE,%d,%f,%f,%d",
    &room,
    &temperature,
    &humidity,
    &smoke
  );

  if (fields != 4) {

    Serial.println("Invalid message format.");

    return;
  }

  if (room < 1 || room > 2) {

    Serial.println("Invalid room number.");

    return;
  }

  Serial.println("FIRE ALERT RECEIVED");

  Serial.print("Room: ");
  Serial.println(room);

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Smoke: ");
  Serial.println(smoke);

  // Independent cooldown for each room
  unsigned long now = millis();

  if (!alertSent[room] ||
      now - lastAlert[room] >= alertCooldown) {

    bool success = sendWhatsApp(
      room,
      temperature,
      humidity,
      smoke
    );

    if (success) {

      lastAlert[room] = now;
      alertSent[room] = true;

    }

  } else {

    Serial.println("Room alert is in cooldown.");

  }
}

// ================= SETUP =================

void setup() {

  Serial.begin(115200);

  // ESP32 UART2
  Serial2.begin(
    9600,
    SERIAL_8N1,
    RXD2,
    TXD2
  );

  connectWiFi();

  Serial.println("ESP32 Fire Detection Ready");

}

// ================= MAIN LOOP =================

void loop() {

  // WiFi reconnection
  if (WiFi.status() != WL_CONNECTED &&
      millis() - lastWiFiAttempt >= 10000) {

    lastWiFiAttempt = millis();

    Serial.println("Reconnecting WiFi...");

    WiFi.reconnect();
  }

  // Receive Arduino data
  while (Serial2.available()) {

    char incoming = Serial2.read();

    if (incoming == '\n') {

      if (receivedData.length() > 0) {

        processData(receivedData);

      }

      receivedData = "";

    }
    else if (incoming != '\r') {

      receivedData += incoming;

      if (receivedData.length() > 100) {

        receivedData = "";

        Serial.println("Message too long. Cleared.");

      }
    }
  }
}