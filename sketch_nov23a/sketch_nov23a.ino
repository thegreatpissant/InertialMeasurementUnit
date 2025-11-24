/*
 * From https://lastminuteengineers.com/mpu6050-accel-gyro-arduino-tutorial/
 */
#include <Wire.h>
const int MPU = 0x68;
int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;
uint8_t sampleRate;
char buffer[1024];
void setup() {
  Wire.begin();
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  Serial.begin(9600);
}

void Sensors() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14, true);
  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
  Tmp = Wire.read() << 8 | Wire.read();
  GyX = Wire.read() << 8 | Wire.read();
  GyY = Wire.read() << 8 | Wire.read();
  GyZ = Wire.read() << 8 | Wire.read();
  sprintf(buffer, "Temp: %5d ", Tmp);
  Serial.print(buffer);
  sprintf(buffer, "Accelerometer: X = %6d| Y = %6d | Z = %6d ", AcX, AcY, AcZ);
  Serial.print(buffer);
  sprintf(buffer, "Gyroscope: X  = %6d | Y = %6d | Z = %6d", GyX, GyY, GyZ);
}
void Information() {
  Wire.beginTransmission(MPU);
  Wire.write(0x19);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 1, true);
  sampleRate = Wire.read();
  sprintf(buffer, "Sample Rate: %x", sampleRate);
}
void loop() {
  Sensors();
  // Information();
  Serial.println(buffer);
  delay(1000);
}
