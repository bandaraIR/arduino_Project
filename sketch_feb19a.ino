#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "IR";
const char* password = "imal2003";

const char* serverUrl = "http://172.20.10.4:5001/red";

#define RED_LED    27
#define GREEN_LED  26
#define BLUE_LED   25

void sendSignal(String status) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String json = "{\"status\":\"" + status + "\"}";
    http.POST(json);
    http.end();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println("WiFi Connected!");
}

void loop() {

  // RED ON
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
  sendSignal("ON");
  delay(5000);

  // YELLOW
  digitalWrite(RED_LED, LOW);
  digitalWrite(BLUE_LED, HIGH);
  sendSignal("OFF");
  delay(1000);

  // GREEN
  digitalWrite(BLUE_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  sendSignal("OFF");
  delay(2000);
}
