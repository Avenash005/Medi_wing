/*
  ================================================================
  MEDIWING - DS18B20 Temperature Sensor Test
  ================================================================
  This is the waterproof probe temperature sensor (metal tip,
  3-wire cable: red, black, yellow).

  WIRING:
    Red wire (VCC)    -> ESP32 3.3V
    Black wire (GND)  -> ESP32 GND
    Yellow wire (DATA) -> ESP32 GPIO4

  IMPORTANT: This sensor needs a 4.7k ohm resistor connected
  between the yellow DATA wire and the red VCC wire (3.3V).
  This is called a "pull-up resistor" and the sensor will NOT
  work reliably without it - you'll get -127 C readings.

  LIBRARIES REQUIRED (Sketch -> Include Library -> Manage Libraries):
    "OneWire" by Jim Studt / Paul Stoffregen
    "DallasTemperature" by Miles Burton
  ================================================================
*/

#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 4

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("MEDIWING - DS18B20 Temperature Test");

  sensors.begin();

  int deviceCount = sensors.getDeviceCount();
  Serial.print("Found ");
  Serial.print(deviceCount);
  Serial.println(" temperature sensor(s) on the bus.");

  if (deviceCount == 0) {
    Serial.println("No sensor found! Check wiring and the 4.7k pull-up resistor.");
  }
}

void loop() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("Error: sensor disconnected or pull-up resistor missing.");
  } else {
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.print(" C  (");
    Serial.print(tempC * 9.0 / 5.0 + 32.0);
    Serial.println(" F)");
  }

  delay(1000);
}
