#include "capteur.h"

const int I2C_adress_MPU = 0x68; // I2C Address of the MPU6050. 
int16_t Beschleunigung_x, Beschleunigung_y, Beschleunigung_z;  

// Variables for the Accelerometer sensor 
int16_t gyro_x, gyro_y, gyro_z; // Variables for the Gyroscope 
int16_t Temperatur; // Variable in which the temperature is saved 

float acc_sensitivity = 16384.0;
float gyro_sensitivity = 131.0;

void capteurSetup() { 
  Wire.begin(); 
  Wire.beginTransmission(I2C_adress_MPU); // Starting the I2C transmission 
  Wire.write(0x6B);  
  Wire.write(0);  
  Wire.endTransmission(true); 
}

Readings getReadings() {
  Readings reads;
  Wire.beginTransmission(I2C_adress_MPU); 
  Wire.write(0x3B);  
  Wire.endTransmission(false);  
  Wire.requestFrom(I2C_adress_MPU, 7*2, true);  
  Beschleunigung_x = Wire.read()<<8 | Wire.read(); 
  Beschleunigung_y = Wire.read()<<8 | Wire.read(); 
  Beschleunigung_z = Wire.read()<<8 | Wire.read(); 
  Temperatur = Wire.read()<<8 | Wire.read(); 
  gyro_x = Wire.read()<<8 | Wire.read(); 
  gyro_y = Wire.read()<<8 | Wire.read(); 
  gyro_z = Wire.read()<<8 | Wire.read(); 

  reads.ax = Beschleunigung_x / acc_sensitivity;
  reads.ay = Beschleunigung_y / acc_sensitivity;
  reads.az = Beschleunigung_z / acc_sensitivity;

  reads.gx = gyro_x / gyro_sensitivity;
  reads.gy = gyro_y / gyro_sensitivity;
  reads.gz = gyro_z / gyro_sensitivity;

  return reads;
}

Angles calculateAngles(Readings r) {
    Angles result;

    // Rotação ao redor do eixo X
    result.x = atan2f(r.az, -r.ay) * 180.0f / PI;

    // Rotação ao redor do eixo Z
    result.z = atan2f(
        -r.ax,
        sqrtf(r.ay * r.ay + r.az * r.az)
    ) * 180.0f / PI;

    return result;
}