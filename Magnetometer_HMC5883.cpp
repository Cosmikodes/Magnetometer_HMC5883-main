#include "Magnetometer_HMC5883.h"

#define HMC5883_ADDR 0x1E
#define CONFIG_REG_A 0x00
#define CONFIG_REG_B 0x01
#define MODE_REG 0x02
#define DATA_REG 0x03

Magnetometer_HMC5883::Magnetometer_HMC5883() {
  // Constructor
}

void Magnetometer_HMC5883::begin() {
  Wire.begin();
  Wire.beginTransmission(HMC5883_ADDR);
  Wire.write(CONFIG_REG_A);
  Wire.write(0x70); // 8 sample average, 15 Hz data output rate
  Wire.endTransmission();

  Wire.beginTransmission(HMC5883_ADDR);
  Wire.write(CONFIG_REG_B);
  Wire.write(0x20); // Gain = 1.3 Ga
  Wire.endTransmission();

  Wire.beginTransmission(HMC5883_ADDR);
  Wire.write(MODE_REG);
  Wire.write(0x00); // Continuous measurement mode
  Wire.endTransmission();
}

void Magnetometer_HMC5883::readRawValues(int16_t* rawValues) {
  Wire.beginTransmission(HMC5883_ADDR);
  Wire.write(DATA_REG);
  Wire.endTransmission(false);
  Wire.requestFrom(HMC5883_ADDR, 6, true);

  for (int i = 0; i < 3; i++) {
    rawValues[i] = Wire.read() << 8 | Wire.read();
  }
}

void Magnetometer_HMC5883::readScaledValues(float* scaledValues) {
  int16_t rawValues[3];
  readRawValues(rawValues);

  scaledValues[0] = rawValues[0] * 0.92; // Scale factor for X-axis
  scaledValues[1] = rawValues[1] * 0.92; // Scale factor for Y-axis
  scaledValues[2] = rawValues[2] * 0.92; // Scale factor for Z-axis
}

