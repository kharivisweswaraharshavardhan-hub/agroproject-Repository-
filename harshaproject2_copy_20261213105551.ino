#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT11

const int soilPin = 34;
const int buzzerPin = 5;   //  GPIO 5 ONLY

DHT dht(DHTPIN, DHTTYPE);

float prevTemp = 0;
bool firstRun = true;
int readSoil() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(soilPin);
    delay(10);
  }
  return sum / 10;
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);   // ensure OFF

  Serial.println("System Started...");
}

void loop() {

  int soilValue = readSoil();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT error!");
    delay(2000);
    return;
  }

  //  BUZZER ALERT (FIXED FOR ALL BUZZER TYPES)
  if (!firstRun) {
    float diff = abs(temperature - prevTemp);

    if (diff >= 0.3) {
      Serial.println("⚠ Temperature Changed!");

      tone(buzzerPin, 1000);  //  1kHz sound
      delay(500);
      noTone(buzzerPin);
    }
  } else {
    firstRun = false;
  }

  prevTemp = temperature;

  //  Soil moisture (safe conversion)
  int moisturePercent = 100 - (soilValue * 100 / 4095);
  moisturePercent = constrain(moisturePercent, 0, 100);

  //  Serial output
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Soil Moisture: ");
  Serial.print(moisturePercent);
  Serial.println(" %");

  Serial.println("----------------------");

  delay(2000);
}