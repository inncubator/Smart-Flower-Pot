// Blynk Config
// #define BLYNK_TEMPLATE_ID "TMPL4KNN1-VFn"
// #define BLYNK_TEMPLATE_NAME "FlowerPot"

//#define BLYNK_TEMPLATE_ID "TMPL4KNN1-VFn"
//#define BLYNK_TEMPLATE_NAME "FlowerPot"
#define BLYNK_FIRMWARE_VERSION "1.1"
#define BLYNK_PRINT Serial

// Libraries
#include <Arduino.h>
#include <EEPROM.h>
#include <Wire.h>
#include "Adafruit_MAX1704X.h"
#include "BlynkEdgent.h"
#include "esp_wifi.h"

Adafruit_MAX17048 maxlipo;

// Important Pins
#define PUMP_PIN 35
#define SOIL_SENSOR_PIN 7
#define LED_PIN 2

// Pump PWM
#define PUMP_PWM 255

// Soil Thresholds
#define DRY 2700
#define HYDRATE 1600

// Variable Definition
int SOIL = 0;
float soil_percent = 0.0;
int PERCENT = 0;
float VOLTAGE = 0.0;

// Function to get the wake-up duration
BLYNK_WRITE(V0){
  uint8_t sleepTime = param.asInt();
  if (sleepTime == 0) sleepTime = 1;
  if (EEPROM.read(0) != sleepTime){
    EEPROM.write(0, sleepTime);
    EEPROM.commit();
    delay(100);
  }
}

// 2 Functions to get the soil moisture thresholds
BLYNK_WRITE(V4){
  uint8_t lowerThreshold = param.asInt();
  uint8_t upperThreshold = EEPROM.read(2);
  
  if (lowerThreshold >= upperThreshold) {
    Blynk.virtualWrite(V4, EEPROM.read(1)); // Revert to previous valid value
    return;
  }
  EEPROM.write(1, lowerThreshold);
  EEPROM.commit();
}

BLYNK_WRITE(V5){
  uint8_t upperThreshold = param.asInt();
  uint8_t lowerThreshold = EEPROM.read(1);
  
  if (upperThreshold <= lowerThreshold) {
    Blynk.virtualWrite(V5, EEPROM.read(2)); // Revert to previous valid value
    return;
  }
  EEPROM.write(2, upperThreshold);
  EEPROM.commit();
}

// Function to read the analog soil sensor
void readSensor(int *SOIL) {
  int soilValueSum = 0;
  for (int i = 0; i < 20; i++) {
    soilValueSum += analogRead(SOIL_SENSOR_PIN);
    delay(50);
  }
  *SOIL = soilValueSum / 20;
}

// Function to read the battery status
void readBattery(int *PERCENT, float *VOLTAGE) {
  *PERCENT = maxlipo.cellPercent();
  *VOLTAGE = maxlipo.cellVoltage();
}

// Function to send data to the cloud
void sendData(int *SOIL, int *PERCENT, float *VOLTAGE) {
  soil_percent = 100.0 * ((float)(DRY - *SOIL) / (DRY - HYDRATE));
  Blynk.virtualWrite(V1, *PERCENT);
  Blynk.virtualWrite(V2, soil_percent);
  Blynk.virtualWrite(V3, *VOLTAGE);
}

void setup() {
  Serial.begin(115200);

  pinMode(PUMP_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(SOIL_SENSOR_PIN, INPUT);

  Wire.begin(47, 48);
  EEPROM.begin(3);
  BlynkEdgent.begin();
  maxlipo.begin();
}

void loop() {
  if(!digitalRead(38)) BlynkEdgent.ResetConfig();
  for(int i = 0; i < 120; i++){
    if(Blynk.connected()) {
      Blynk.syncVirtual(V0, V4, V5);
      break;}
    BlynkEdgent.run();
    delay(1000);}
  
  readSensor(&SOIL);
  readBattery(&PERCENT, &VOLTAGE);
  sendData(&SOIL, &PERCENT, &VOLTAGE);

  uint8_t lowerThreshold = EEPROM.read(1);
  uint8_t upperThreshold = EEPROM.read(2);

// Konstant

/*
  if (soil_percent < lowerThreshold) {    
    analogWrite(PUMP_PIN, PUMP_PWM);
    while (soil_percent < upperThreshold) {
      readSensor(&SOIL);
      readBattery(&PERCENT, &VOLTAGE);
      sendData(&SOIL, &PERCENT, &VOLTAGE);
      delay(50);
    }
    analogWrite(PUMP_PIN, 0);
    sendData(&SOIL, &PERCENT, &VOLTAGE);
    delay(500);
  }

  esp_sleep_enable_timer_wakeup(EEPROM.read(0) * 60 * 1000 * 1000);

  Blynk.disconnect();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  esp_deep_sleep_start();
  */

// Pause

 if (soil_percent < lowerThreshold) {    
  while (soil_percent < upperThreshold) {
    unsigned long startTime = millis();
    int pumpPWM = 200; // Starte mit PWM = 120
    
    while (millis() - startTime < 5000) { // Maximal 5 Sekunden Laufzeit
      analogWrite(PUMP_PIN, pumpPWM);
      readSensor(&SOIL);
      readBattery(&PERCENT, &VOLTAGE);
      sendData(&SOIL, &PERCENT, &VOLTAGE);
      
      if (soil_percent >= upperThreshold) { // Falls genug Wasser im Boden ist -> Stopp
        break;
      }

      // Erhöhe PWM schrittweise (alle 250ms um 10)
      if (pumpPWM < 200) {
        pumpPWM += 10;
        if (pumpPWM > 255) pumpPWM = 255; // Maximalwert begrenzen
      }

      delay(250);
    }

    // Pumpe ausschalten
    analogWrite(PUMP_PIN, 0);
    sendData(&SOIL, &PERCENT, &VOLTAGE);

    // Falls die Pflanze genug Wasser hat, sofort raus aus der Schleife
    if (soil_percent >= upperThreshold) {
      break;
    }

    // 5 Sekunden Pause, bevor eine neue Runde beginnt
    delay(5000);

    // Sensor nochmal auslesen, bevor der nächste Zyklus beginnt
    readSensor(&SOIL);
  }
}

esp_sleep_enable_timer_wakeup(EEPROM.read(0) * 60 * 60 * 1000 * 1000); // Umrechnung von us in h

Blynk.disconnect();
WiFi.disconnect(true);
WiFi.mode(WIFI_OFF);
esp_deep_sleep_start();
}