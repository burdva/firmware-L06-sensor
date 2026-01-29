#ifndef _L06MANAGER_H
#define _L06MANAGER_H

float tankCircumference = 0.9398; // Circumference of the cylindrical tank in meters (0.5m) 310mm
// LPG (Liquefied Petroleum Gas) typically has a density of approximately 493 kg/m³ to 580 kg/m³ 
// depending on temperature and the exact composition (usually a mix of propane and butane). 
// For simplicity, We'll use 540 kg/m³, which is a common average for LPG.
int tankHeight = 0;  // Height of tank in mm (1 meter)
const float densityLPG = 540.0; // Density of LPG in kg/m³ (average value)
int level = 0;
float percentageFull = 0.0;
float levelMeters = 0.0;
float orderLevelThreshold = 0.0;
float area = 0.0;
float volume = 0.0;
float mass = 0.0;
float temperature = 0.0;
int signalStrength = 0;
int angle = 0;
int dataUploadNetworkCounter = 0;
const float BLIND_ZONE_MM = 30.0;
float previousLevel = 0.0;
int consistentReadings = 0;
const int REQUIRED_CONSISTENCY = 10;
const int MIN_SIGNAL_STRENGTH_MV = 1359; // 1359
String sensorMsg = "";
String sensorRawMsg = "";
int networkSignalStrength = 0;

bool simModuleReady = 0;

bool createDeviceOnStart = 0;

void L06Setup() {
    // ultrasonicSerial.end();
    // ultrasonicSerial.begin(9600, SERIAL_8N1, 4, 5);
    // delay(200);
    Serial.println(F("********************************* LO6 SERIAL SETUP START ***************************************"));
    // applicationReady = true;
    #if defined(ESP32)
      ultrasonicSerial.begin(115200, SERIAL_8N1, RX_PIN_1, TX_PIN_1); //set trigger as output & echo pin as input
    #else
      ultrasonicSerial.begin(115200); //set trigger as output & echo pin as input
    #endif
    while(!ultrasonicSerial) {
      ; // wait for module for connect.
    }

    Serial.println(F("********************************* LO6 SERIAL SETUP END.  ***************************************"));
}

void sendTriggerPulse() {
  pinMode(TX_PIN_1, OUTPUT);
  digitalWrite(TX_PIN_1, HIGH);
  delayMicroseconds(800); // Short trigger pulse of 800 microseconds
  digitalWrite(TX_PIN_1, LOW); // Falling edge to trigger the sensor
  delay(750); // Wait for data availability
}

void readSensorData(uint8_t* data, int length) {
  for (int i = 0; i < length; i++) {
    data[i] = ultrasonicSerial.read();
    Serial.print(F("Data["));
    Serial.print(i);
    Serial.print(F("]: "));
    Serial.print(data[i]);
    Serial.print(F(" = 0X"));
    Serial.print(data[i], HEX);
    Serial.println(F(" in hex."));
  }
}

void setupSensorControlSwitch() {
  Serial.println(F("Setting up sensor switch PIN"));
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(TB_PIN_1, OUTPUT);
}

void powerSensorOn() {
  digitalWrite(TB_PIN_1, HIGH);  // turn the LED on (HIGH is the voltage level)
  delay(2000L);
}

void powerSensorOff() {
  digitalWrite(TB_PIN_1, LOW);   // turn the LED off by making the voltage LOW
  delay(2000L);
}

void flushSerial() {
  // Flush the buffer before reading
  while (ultrasonicSerial.available() > 0) {
    ultrasonicSerial.read();
  }
}

void calculateMass(int distance) {
      // Calculate the liquid level
    // int level = tankHeight - distance;  // Level in mm
    level = distance;  // Level in mm
    if (level < 0) level = 0;           // Prevent negative values

    // Calculate the percentage of gas remaining in the tank
    percentageFull = ((float) level / (float) tankHeight) * 100;

    if(percentageFull < 10) {
      percentageFull = 10;
    }

    // Convert level to meters
    levelMeters = level / 1000.0;

    // Calculate the volume in cubic meters
    area = (tankCircumference * tankCircumference) / (4.0 * PI); // Area in m²: C²/(4π)
    volume = area * levelMeters;  // Volume in m³

    // Calculate the mass in kg using LPG density
    mass = volume * densityLPG;

    // Print the liquid level and mass
    Serial.print(F("Liquid Level: "));
    Serial.print(level);
    Serial.println(F(" mm"));

    Serial.print(F("Volume: "));
    Serial.print(volume, 3);
    Serial.println(F(" m³"));

    Serial.print(F("Mass of LPG: "));
    Serial.print(mass, 2);
    Serial.println(F(" kg"));

    Serial.print(F("Percentage of Gas Remaining: "));
    Serial.print(percentageFull, 2);
    Serial.println(F(" %"));
}


// L06
void parseSensorData(uint8_t* data) {
  if (data[0] == 0xFF) { // Start byte check
    // Temperature compensation, etc.
    int temperatureRaw = (data[3] << 8) | data[4];
    temperature = temperatureRaw / 10.0;

    // Extract signal strength
    int signalStrength = (data[5] << 8) | data[6];

    // Extract horizontal inclination
    int angle = (data[7] << 8) | data[8];
    angle = angle / 10.0;

    // Additional calculations...
    // Calculate checksum
    uint16_t checksum = 0; // Use uint16_t to prevent overflow during accumulation
    for (int i = 0; i < 9; i++) {
      checksum += data[i];
    }
    checksum &= 0xFF;

    // Validate checksum
    if (checksum == data[9]) {
      Serial.println("Checksum passes: Valid data received");
      // Print the parsed data
      Serial.print(F("Temperature: "));
      Serial.print(temperature);
      Serial.println(F(" °C"));

      Serial.print(F("Signal Strength: "));
      Serial.print(signalStrength);
      Serial.println(F(" mV"));

      Serial.print(F("Horizontal Inclination: "));
      Serial.print(angle);
      Serial.println(F("°"));
    } else {
      Serial.print(F("❌ Checksum error: Invalid data received. Calculated checksum: 0x"));
      Serial.print(checksum, HEX);
      Serial.print(F(" but received: 0x"));
      Serial.println(data[9], HEX);
    }

    // Extract distance
    int distance = (data[1] << 8) | data[2];
    
    // Handle out of range condition
    if (distance == 0xFFFF) { // Example condition for invalid distance
      level = 30;
      Serial.println(F("❌ Distance out of range"));

    } else if(distance == 0xFFFD) {
      level = 0.0;
      Serial.println(F("❌ No liquid detected"));
    } else {
      if (distance < BLIND_ZONE_MM) {
        Serial.println(F("❌ Liquid level is in the sensor blind zone - assuming level is zero or close to empty."));
        level = 5.0;

        consistentReadings++;
        if (consistentReadings >= REQUIRED_CONSISTENCY) {
            previousLevel = 0.0; // Confirm it is zero after consistent readings below the blind zone
            Serial.println(F("❌ Liquid level confirmed below sensor blind zone."));
        }

      } else if (abs(distance - previousLevel) > 50 && signalStrength < MIN_SIGNAL_STRENGTH_MV) {
          // If there is a sudden change beyond a threshold (50 mm), consider it noise
          Serial.println(F("❌ Sudden fluctuation detected. Discarding this reading."));
          previousLevel = 0.0;
          level = 0.0;
      } else {
          // Level is consistent; update the previous level
          consistentReadings = 0;
          previousLevel = distance;
          if(level > tankHeight) {
            level = tankHeight;
          } else {
            level = distance;
          }
          Serial.print(F("Current Level: "));
          Serial.println(level);
      }
      Serial.print(F("Level value (Distance): "));
      Serial.print(level);
      Serial.println(F(" mm"));

      calculateMass(level);

    }
  } else if (data[0] == 0xFD) { // No liquid detected
    Serial.println(F("❌ No liquid detected"));
  } else {
    Serial.print(F("❌ Invalid start byte: "));
    Serial.println(data[0], HEX);
  }
}

// L06
void readL06Sensor() {
    unsigned long currentMillis = millis();
    if (currentMillis - ultrasonicPreviousMillis >= ultrasonicInterval) 
    {
      ultrasonicPreviousMillis = currentMillis;
      Serial.println(F("----------------------------------------------| L06 START |----------------------------------------------"));
      flushSerial();
      sendTriggerPulse();
      int availableData = ultrasonicSerial.available();
      // Check if enough data is available
      if (availableData >= 10) {
        uint8_t data[10];
        readSensorData(data, 10);
        parseSensorData(data);
        if (level != 0 && (signalStrength > MIN_SIGNAL_STRENGTH_MV || level < 40)) {
          // updateTankLevel();
        }
      } else {
        Serial.println("\n❌ No data available from sensor\n");
      }
      Serial.println(F("----------------------------------------------| L06 END |----------------------------------------------"));
    } else {
      Serial.println("...");
    }
}

#endif 