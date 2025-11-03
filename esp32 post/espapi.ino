#include <WiFi.h>
#include <HTTPClient.h>

// WiFi credentials
const char* ssid = "hotspot";
const char* password = "12345678";


// Example: http://10.207.196.26:8000
const char* serverName = "http://10.207.196.26:8000/update";


// Time (for testing, static timestamps)
String created_at = "2025-10-25T10:00:00Z";
String updated_at = "2025-10-25T10:05:00Z";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi connected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {

    // Build JSON data
    String jsonData = "{";
    jsonData += "\"device_id\": \"899238923882\",";
    jsonData += "\"created_at\": \"" + created_at + "\",";
    jsonData += "\"updated_at\": \"" + updated_at + "\",";
    jsonData += "\"sensor\": [";

    // Sensor 1
    jsonData += "{";
    jsonData += "\"sensor_id\": \"99129281\",";
    jsonData += "\"sensor_name\": \"soil moisture 1\",";
    jsonData += "\"value\": 25,";
    jsonData += "\"created_at\": \"" + created_at + "\",";
    jsonData += "\"updated_at\": \"" + updated_at + "\"";
    jsonData += "},";

    // Sensor 2
    jsonData += "{";
    jsonData += "\"sensor_id\": \"99129221\",";
    jsonData += "\"sensor_name\": \"soil moisture 2\",";
    jsonData += "\"value\": 25,";
    jsonData += "\"created_at\": \"" + created_at + "\",";
    jsonData += "\"updated_at\": \"" + updated_at + "\"";
    jsonData += "},";

    // Sensor 3
    jsonData += "{";
    jsonData += "\"sensor_id\": \"99129281\",";
    jsonData += "\"sensor_name\": \"temperature sensor\",";
    jsonData += "\"value\": 25,";
    jsonData += "\"created_at\": \"" + created_at + "\",";
    jsonData += "\"updated_at\": \"" + updated_at + "\"";
    jsonData += "}";

    jsonData += "]}";

    // Debug print
    Serial.println("\n📤 Sending JSON payload:");
    Serial.println(jsonData);

    // HTTP POST
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(jsonData);

    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Server Response: " + response);
    }

    http.end();
  } else {
    Serial.println("❌ WiFi Disconnected!");
  }

  delay(10000); // send data every 5 seconds
}
