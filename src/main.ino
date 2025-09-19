#include "ColorSensor.h"

// Pines de conexión del TCS3200
const byte S0 = 8, S1 = 9, S2 = 12, S3 = 11, OUTPIN = 10;

// Creamos objeto sensor apuntando al piso
ColorSensor floorSensor({S0, S1, S2, S3, OUTPIN}, ColorSensor::S20);

void setup() {
  Serial.begin(9600);
  floorSensor.begin();

  Serial.println(F("  'b' -> calibrar negro"));
  Serial.println(F("  'w' -> calibrar blanco"));
}

void loop() {
  // calibrar desde la cli
  if (Serial.available()) {
    char c = tolower(Serial.read());
    if (c == 'b') { floorSensor.calibrateBlack(); Serial.println(F("OK negro.")); }
    if (c == 'w') { floorSensor.calibrateWhite(); Serial.println(F("OK blanco.")); }
  }

  // Lectura de color
  uint8_t R,G,B;
  floorSensor.readRGB(R,G,B);
  Serial.println("RGB: " + String(R) + "," + String(G) + "," + String(B) + " color -> " + floorSensor.classifyColor(R,G,B));

  delay(300);
}



