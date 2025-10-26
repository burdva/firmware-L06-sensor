#ifndef _SENSOR_H
#define _SENSOR_H

#include <Arduino.h>

#define RX_PIN_1 4 // RX pin connected to TX of Ultrasonic sensor
#define TX_PIN_1 5 // TX pin connected to RX of Ultrasonic sensor
#define TB_PIN_1 14 // Sensor power switch transistor control pin
HardwareSerial ultrasonicSerial(1);

unsigned long ultrasonicPreviousMillis = 0;
const unsigned long ultrasonicInterval = 1 * 5 * 1000; // 1/2 minutes in milliseconds

#include "SensorL06Manager.h"

void SensorSetup() {
  Serial.println(F("********************************* SENSOR SETUP START ***************************************"));
  powerSensorOn(); // Power on the sensor by setting the transistor base pin to high
  L06Setup();
  Serial.println(F("********************************* SENSOR SETUP END.  ***************************************"));
}

void readSensor() {
  Serial.println(F("********************************* SENSOR READ START ***************************************"));
  readL06Sensor();
  Serial.println(F("********************************* SENSOR READ END.  ***************************************"));
}

#endif 