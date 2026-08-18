#include <Magnetometer_HMC5883.h>

Magnetometer_HMC5883 magnetometer;

void setup() {
  Serial.begin(9600);
  magnetometer.begin();
}

void loop() {
  float scaledValues[3];
  magnetometer.readScaledValues(scaledValues);

  Serial.print("Magnetic Field (X): ");
  Serial.print(scaledValues[0]);
  Serial.print(" µT\t");

  Serial.print("Magnetic Field (Y): ");
  Serial.print(scaledValues[1]);
  Serial.print(" µT\t");

  Serial.print("Magnetic Field (Z): ");
  Serial.print(scaledValues[2]);
  Serial.println(" µT");

  delay(1000);
}

