#ifndef MAGNETOMETER_HMC5883_H
#define MAGNETOMETER_HMC5883_H

#include <Arduino.h>
#include <Wire.h>

class Magnetometer_HMC5883 {
  public:
    Magnetometer_HMC5883();
    void begin();
    void readRawValues(int16_t* rawValues);
    void readScaledValues(float* scaledValues);
};

#endif

