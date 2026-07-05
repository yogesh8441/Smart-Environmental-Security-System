#include <Wire.h>
#include <WiFi.h>
#include <ThingSpeak.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <ThingSpeak.h>
#include <HTTPClient.h>
#include <HTTPClient.h>
#include <time.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define PIR_PIN 4
#define LED_PIN 2
#define BUZZER_PIN 27

// WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";
// NTP Time
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;      // India = UTC+5:30
const int daylightOffset_sec = 0;

// ThingSpeak
WiFiClient client;
unsigned long channelID = 3420699;
const char* writeAPIKey = "UUGUJGVB3MFK2CBZ";
// Telegram
const char* botToken = "7652536026:AAH0BXbHmmVn-bED9Dh9_pbbYitAFTrgvls";
const char* chatID = "5529902099";

bool lastMotionState = false;

// Variables
float temperature = 0;
float humidity = 0;

bool motion = false;
bool lastMotion = false;
unsigned long motionHoldUntil = 0;

int motionCount = 0;

unsigned long lastUpload = 0;
const unsigned long uploadInterval = 20000;

void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  Wire.begin(21,22);

  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
    Serial.println("OLED Failed");
    while(1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // WiFi
  WiFi.begin(ssid,password);

  Serial.print("Connecting");

  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println();
Serial.println("WiFi Connected");
configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

Serial.println("Getting Time...");

ThingSpeak.begin(client);

Serial.println("System Ready");
}
void sendTelegramMessage(String message) {

  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;

  String url = "https://api.telegram.org/bot" + String(botToken) + "/sendMessage";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  String payload =
    "{\"chat_id\":\"" + String(chatID) +
    "\",\"text\":\"" + message + "\"}";

  int httpCode = http.POST(payload);

  Serial.print("Telegram Status: ");
  Serial.println(httpCode);

  if (httpCode > 0) {
    Serial.println(http.getString());
  }

  http.end();
}
String getDateTime() {

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return "Time Not Available";
  }

  char buffer[50];

  strftime(buffer, sizeof(buffer), "%d-%m-%Y %I:%M:%S %p", &timeinfo);

  return String(buffer);
}
void loop() {

  // Read Sensors
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  bool pirState = digitalRead(PIR_PIN);

if (pirState) {
  motionHoldUntil = millis() + 10000;   // Hold motion for 10 sec
}

motion = (millis() < motionHoldUntil);
 // Telegram Alert (Only once when motion starts)
if (motion && !lastMotionState) {

String msg = "🚨 SMART ENVIRONMENTAL SECURITY SYSTEM 🚨\n\n";

msg += "⚠️ MOTION DETECTED!\n\n";

msg += "🌡 Temperature : ";
msg += String(temperature, 1);
msg += " °C\n";

msg += "💧 Humidity : ";
msg += String(humidity, 1);
msg += " %\n";

msg += "🔢 Motion Count : ";
msg += String(motionCount + 1);

msg += "\n";

msg += "🕒 Time : ";
msg += getDateTime();

msg += "\n\n📡 ESP32 Security Alert";
sendTelegramMessage(msg);
}

lastMotionState = motion;

  // Motion Counter
  if (motion && !lastMotion) {
    motionCount++;
  }
  lastMotion = motion;

  // LED & Buzzer
  if (motion) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

 // OLED Display

display.clearDisplay();

if (motion) {

  display.setTextSize(2);
  display.setCursor(18,0);
  display.println("ALERT!");

  display.drawFastHLine(0,22,128,SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(0,30);
  display.println("MOTION DETECTED");

  display.setCursor(0,45);
  display.print("TEMP : ");
  display.print(temperature,1);
  display.println(" C");

  display.setCursor(0,56);
  display.print("COUNT:");
  display.println(motionCount);

  display.display();

  delay(3000);

}else {

  display.setTextSize(1);

  display.setCursor(12, 0);
  display.println("SMART SECURITY");

  display.setCursor(0, 16);
  display.print("Temp : ");
  display.print(temperature, 1);
  display.println(" C");

  display.setCursor(0, 28);
  display.print("Hum  : ");
  display.print(humidity, 1);
  display.println(" %");

  display.setCursor(0, 40);
  display.print("Motion : SAFE");

  display.setCursor(0, 52);
  display.print("Count : ");
  display.println(motionCount);

}

display.display();
  // Serial Monitor
  Serial.println("------------------------");
  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Motion: ");
  Serial.println(motion ? "DETECTED" : "NO MOTION");

  Serial.print("Count: ");
  Serial.println(motionCount);
  //================ ThingSpeak Upload ================

if (WiFi.status() == WL_CONNECTED &&
    millis() - lastUpload >= uploadInterval) {

  ThingSpeak.setField(1, motion ? 1 : 0);
  ThingSpeak.setField(2, temperature);
  ThingSpeak.setField(3, humidity);
  ThingSpeak.setField(4, motionCount);

  int status = ThingSpeak.writeFields(channelID, writeAPIKey);

  Serial.print("ThingSpeak Status: ");
  Serial.println(status);

  lastUpload = millis();
}

  delay(300);
}