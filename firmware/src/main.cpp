#include <Arduino.h>
#include <DHT.h>

// ESP32-S3 pins
constexpr int PIN_DHT = 15, PIN_LIGHT = 4, PIN_SOIL = 5;
constexpr int PIN_R = 16, PIN_G = 17, PIN_B = 18;

// raw readings for 0% and 100% for the soil moisture and light sensors
constexpr int SOIL_DRY_RAW = 4095, SOIL_WET_RAW = 1311;
constexpr int LIGHT_DARK_RAW = 4095, LIGHT_BRIGHT_RAW = 117;

DHT dht(PIN_DHT, DHT11);

// turns a raw reading into 0-100 %, whichever direction the sensor runs
float pct(int raw, int at0, int at100) {
  return constrain((raw - at0) * 100.0f / (at100 - at0), 0.0f, 100.0f);
}

// sets the RGB LED to the given color, 0-255 each
void setLed(int r, int g, int b) {
  analogWrite(PIN_R, r);
  analogWrite(PIN_G, g);
  analogWrite(PIN_B, b);
}

// setup() runs once at startup, loop() runs repeatedly
void setup() {
  Serial.begin(115200);
  dht.begin();
  analogReadResolution(12);
  setLed(0, 0, 40);   // dim blue while starting
  delay(1000);
}

// loop() runs repeatedly after setup() is done
void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int lightRaw = analogRead(PIN_LIGHT);
  int soilRaw = analogRead(PIN_SOIL);
  float light = pct(lightRaw, LIGHT_DARK_RAW, LIGHT_BRIGHT_RAW);
  float soil = pct(soilRaw, SOIL_DRY_RAW, SOIL_WET_RAW);

  if (isnan(t) || isnan(h)) Serial.println("DHT11 read failed");
  
  Serial.printf("temp=%.1fC hum=%.0f%% light=%.0f%% (raw %d) soil=%.0f%% (raw %d)\n",
                t, h, light, lightRaw, soil, soilRaw);

  if (soil < 30) setLed(255, 0, 0);   // red: needs water
  else setLed(0, 255, 0);             // green: fine
  delay(2000);
}