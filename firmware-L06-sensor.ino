#include <Sensor.h>
#include <SoftwareSerial.h>

void setup() {
  Serial.begin(74880);
  while(!Serial) {
      ; // wait for module for connect.
  }
  delay(2000);
  Serial.println("");
	Serial.println("================================================================================");
	Serial.println("|                                                                              |");
	Serial.println("|                    Welcome to the Elec by Burdva Limited                     |");
	Serial.println("|                =============================================                 |");
	Serial.println("|                                                                              |");
	Serial.println("|    Authur:     Ilemobayo Ayejuni King                                        |");
	Serial.println("|    Repository: https://github.com/burdva/firmware-L06-sensor                 |");
	Serial.println("|    Version:    1.0.0                                                         |");
	Serial.println("|    Date:       26th October 2025                                             |");
	Serial.println("|                                                                              |");
	Serial.println("================================================================================");
	Serial.println("");

  SensorSetup();
  delay(2000L);

}

void loop() {
  readSensor();
  delay(2000L);
}