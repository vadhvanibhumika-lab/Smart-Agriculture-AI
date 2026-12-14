
#include <WiFi.h>
#include <ThingSpeak.h>
#include <Wire.h>
#include <RTClib.h>
#include <DHT.h>

// =====================================================
// WIFI
// =====================================================

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

unsigned long channelID = YOUR_CHANNEL_ID;
const char* writeAPIKey = "YOUR_WRITE_API_KEY";

WiFiClient client;

// =====================================================
// DHT22
// =====================================================

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// =====================================================
// RTC DS3231
// =====================================================

RTC_DS3231 rtc;

// =====================================================
// SOIL MOISTURE
// =====================================================

#define SOIL_PIN 34

const int DRY_VALUE = 3000;
const int WET_VALUE = 1050;

// =====================================================
// RAIN SENSOR
// =====================================================

#define RAIN_PIN 35

// =====================================================
// pH SENSOR
// =====================================================

#define PH_PIN 32

const float PH_SLOPE = -8.4;
const float PH_OFFSET = 17.6;

// =====================================================
// THINGSPEAK TIMER
// =====================================================

unsigned long lastUpload = 0;
const unsigned long uploadInterval = 20000;

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("======================================");
  Serial.println("      SMART AGRICULTURE SYSTEM");
  Serial.println("======================================");

  // ADC SETUP

  analogReadResolution(12);

  analogSetPinAttenuation(SOIL_PIN, ADC_11db);
  analogSetPinAttenuation(RAIN_PIN, ADC_11db);
  analogSetPinAttenuation(PH_PIN, ADC_11db);

  Serial.println("ADC Started");

  // DHT22

  dht.begin();
  Serial.println("DHT22 Started");

  // I2C

  Wire.begin(21, 22);
  Serial.println("I2C Started");

  // RTC

  if (!rtc.begin()) {

    Serial.println("RTC NOT FOUND! Check wiring.");

  }
  else {

    Serial.println("RTC FOUND!");

    if (rtc.lostPower()) {

      Serial.println("RTC lost power. Setting date and time.");

      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

    }
  }

  // WIFI

  Serial.println();
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");

  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address : ");
  Serial.println(WiFi.localIP());

  // THINGSPEAK

  ThingSpeak.begin(client);

  Serial.println("ThingSpeak Started!");

  Serial.println("======================================");
  Serial.println("SYSTEM READY");
  Serial.println("======================================");

}

// =====================================================
// LOOP
// =====================================================

void loop() {

  // ===================================================
  // DHT22
  // ===================================================

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // ===================================================
  // RTC
  // ===================================================

  DateTime now = rtc.now();

  // ===================================================
  // SOIL MOISTURE
  // ===================================================

  int soilRaw = analogRead(SOIL_PIN);

  int soilPercent = map(
    soilRaw,
    DRY_VALUE,
    WET_VALUE,
    0,
    100
  );

  soilPercent = constrain(soilPercent, 0, 100);

  // ===================================================
  // RAIN SENSOR - STABLE ANALOG READING
  // ===================================================

  long rainTotal = 0;
  const int RAIN_SAMPLES = 20;

  for (int i = 0; i < RAIN_SAMPLES; i++) {

    rainTotal += analogRead(RAIN_PIN);
    delay(10);

  }

  int rainRaw = rainTotal / RAIN_SAMPLES;

  // Higher raw = less rain
  // Lower raw = more rain

  int rainPercent = map(
    rainRaw,
    4095,
    0,
    0,
    100
  );

  rainPercent = constrain(rainPercent, 0, 100);

  // ===================================================
  // pH SENSOR
  // ===================================================

  long phTotal = 0;
  const int PH_SAMPLES = 20;

  for (int i = 0; i < PH_SAMPLES; i++) {

    phTotal += analogRead(PH_PIN);
    delay(10);

  }

  float phRaw = phTotal / (float)PH_SAMPLES;

  float phVoltage = (phRaw / 4095.0) * 3.3;

  float phValue = (PH_SLOPE * phVoltage) + PH_OFFSET;

  phValue = constrain(phValue, 0.0, 14.0);

  // ===================================================
  // SERIAL MONITOR
  // ===================================================

  Serial.println();
  Serial.println("======================================");

  // DATE

  Serial.print("Date : ");

  if (now.day() < 10) Serial.print("0");

  Serial.print(now.day());
  Serial.print("/");

  if (now.month() < 10) Serial.print("0");

  Serial.print(now.month());
  Serial.print("/");
  Serial.println(now.year());

  // TIME

  Serial.print("Time : ");

  if (now.hour() < 10) Serial.print("0");

  Serial.print(now.hour());
  Serial.print(":");

  if (now.minute() < 10) Serial.print("0");

  Serial.print(now.minute());
  Serial.print(":");

  if (now.second() < 10) Serial.print("0");

  Serial.println(now.second());

  // TEMPERATURE

  if (!isnan(temperature)) {

    Serial.print("Temperature : ");
    Serial.print(temperature, 2);
    Serial.println(" C");

  }
  else {

    Serial.println("Temperature : ERROR");

  }

  // HUMIDITY

  if (!isnan(humidity)) {

    Serial.print("Humidity : ");
    Serial.print(humidity, 2);
    Serial.println(" %");

  }
  else {

    Serial.println("Humidity : ERROR");

  }

  // SOIL MOISTURE

  Serial.print("Raw Soil Value : ");
  Serial.println(soilRaw);

  Serial.print("Soil Moisture : ");
  Serial.print(soilPercent);
  Serial.println(" %");

  if (soilPercent < 30) {

    Serial.println("Soil Status : DRY");

  }
  else if (soilPercent < 60) {

    Serial.println("Soil Status : MODERATE");

  }
  else {

    Serial.println("Soil Status : WET");

  }

  // RAIN

  Serial.print("Rain Raw : ");
  Serial.println(rainRaw);

  Serial.print("Rain : ");
  Serial.print(rainPercent);
  Serial.println(" %");

  // pH

  Serial.print("pH Raw : ");
  Serial.println(phRaw, 0);

  Serial.print("pH Voltage : ");
  Serial.print(phVoltage, 3);
  Serial.println(" V");

  Serial.print("pH Value : ");
  Serial.println(phValue, 2);

  // pH STATUS

  if (phValue < 5.5) {

    Serial.println("pH Status : ACIDIC");

  }
  else if (phValue < 6.5) {

    Serial.println("pH Status : SLIGHTLY ACIDIC");

  }
  else if (phValue <= 7.5) {

    Serial.println("pH Status : NEUTRAL");

  }
  else if (phValue <= 8.5) {

    Serial.println("pH Status : SLIGHTLY ALKALINE");

  }
  else {

    Serial.println("pH Status : ALKALINE");

  }

  Serial.println("======================================");

  // ===================================================
  // THINGSPEAK UPLOAD
  // ===================================================

  if (millis() - lastUpload >= uploadInterval || lastUpload == 0) {

    Serial.println();
    Serial.println("Uploading to ThingSpeak...");

    // FIELD 1 = TEMPERATURE

    if (!isnan(temperature)) {
      ThingSpeak.setField(1, temperature);
    }

    // FIELD 2 = HUMIDITY

    if (!isnan(humidity)) {
      ThingSpeak.setField(2, humidity);
    }

    // FIELD 3 = SOIL MOISTURE

    ThingSpeak.setField(3, soilPercent);

    // FIELD 4 = pH

    ThingSpeak.setField(4, phValue);

    // FIELD 5 = RAIN

    ThingSpeak.setField(5, rainPercent);

    // WRITE TO THINGSPEAK

    int response = ThingSpeak.writeFields(
      channelID,
      writeAPIKey
    );

    if (response == 200) {

      Serial.println("ThingSpeak Upload Successful!");

    }
    else {

      Serial.print("ThingSpeak Upload Failed. Code: ");
      Serial.println(response);

    }

    lastUpload = millis();

  }

  delay(2000);

}
