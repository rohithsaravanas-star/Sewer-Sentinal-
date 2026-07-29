#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define MQ5_PIN 34
#define DHT_PIN 27
#define RELAY_PIN 26

#define DHTTYPE DHT22   // Change to DHT11 if using DHT11
DHT dht(DHT_PIN, DHTTYPE);

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

String statusText = "SAFE";
String fanStatus = "OFF";

int gasThreshold = 1800;

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  dht.begin();

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  Serial.println("Sewer-Sentinel Ready");
  Serial.println("Type: safe, warning, danger, fanon, fanoff, test");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();

    runCommand(command);
  }
}

void runCommand(String command) {
  if (command == "safe") {
    runTestData(500, 28.5, 60);
  }
  else if (command == "warning") {
    runTestData(1600, 30.0, 65);
  }
  else if (command == "danger") {
    runTestData(2300, 32.5, 72);
  }
  else if (command == "fanon") {
    digitalWrite(RELAY_PIN, HIGH);
    fanStatus = "ON";
    statusText = "MANUAL FAN ON";
    showData(0, 0, 0);
  }
  else if (command == "fanoff") {
    digitalWrite(RELAY_PIN, LOW);
    fanStatus = "OFF";
    statusText = "MANUAL FAN OFF";
    showData(0, 0, 0);
  }
  else if (command == "test") {
    runTestData(500, 28.5, 60);
    delay(3000);
    runTestData(1600, 30.0, 65);
    delay(3000);
    runTestData(2300, 32.5, 72);
  }
  else {
    Serial.println("Invalid keyword");
    Serial.println("Use: safe, warning, danger, fanon, fanoff, test");
  }
}

void runTestData(int gasValue, float temp, float hum) {
  if (gasValue >= gasThreshold) {
    statusText = "DANGER";
    fanStatus = "ON";
    digitalWrite(RELAY_PIN, HIGH);
  }
  else if (gasValue >= gasThreshold - 300) {
    statusText = "WARNING";
    fanStatus = "OFF";
    digitalWrite(RELAY_PIN, LOW);
  }
  else {
    statusText = "SAFE";
    fanStatus = "OFF";
    digitalWrite(RELAY_PIN, LOW);
  }

  showData(gasValue, temp, hum);
}

void showData(int gasValue, float temp, float hum) {
  Serial.println("---------------------");
  Serial.print("Gas Value: ");
  Serial.println(gasValue);
  Serial.print("Temperature: ");
  Serial.println(temp);
  Serial.print("Humidity: ");
  Serial.println(hum);
  Serial.print("Status: ");
  Serial.println(statusText);
  Serial.print("Fan: ");
  Serial.println(fanStatus);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("SEWER-SENTINEL");

  display.print("Gas: ");
  display.println(gasValue);

  display.print("Temp: ");
  display.print(temp);
  display.println(" C");

  display.print("Hum: ");
  display.print(hum);
  display.println(" %");

  display.print("Status: ");
  display.println(statusText);

  display.print("Fan: ");
  display.println(fanStatus);

  display.display();
}