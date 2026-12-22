#include <Arduino.h>
#include "Wire.h" // Importing the I2C library. 

typedef struct {
    float ax;
    float ay;
    float az;
    float gx;
    float gy;
    float gz;
} Readings;

typedef struct {
    float x;
    float z;
} Angles;
 
void capteurSetup();

Readings getReadings();

Angles calculateAngles(Readings r);