#include <Arduino.h>
#include <Wire.h>


uint8_t readRegister(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return 0xFF;
  Wire.requestFrom((int)addr, 1);
  if (Wire.available()) return Wire.read();
  return 0xFF;
}

int16_t read16(uint8_t addr, uint8_t regHigh) {
  Wire.beginTransmission(addr);
  Wire.write(regHigh);
  Wire.endTransmission(false);
  Wire.requestFrom((int)addr, 2);
  int16_t hi = Wire.available() ? Wire.read() : 0; // high byte
  int16_t lo = Wire.available() ? Wire.read() : 0; // low byte
  return (hi << 8) | lo; // combine high and low bytes
}

void setup() {
  Serial.begin(115200);
  unsigned long t0 = millis();
  while (!Serial && (millis() - t0) < 2000) delay(10);

  Wire.begin(21, 22); // SDA = GPIO21, SCL = GPIO22
  Serial.println("MPU6050 probe");

  uint8_t who = readRegister(0x68, 0x75); // WHO_AM_I
  Serial.print("WHO_AM_I (0x75) = 0x");
  Serial.println(who, HEX);

  // Wake MPU6050 (clear sleep bit)
  Wire.beginTransmission(0x68);
  Wire.write(0x6B); // PWR_MGMT_1
  Wire.write(0x00);
  Wire.endTransmission();

  delay(100);
}

void loop() {
  // Read accel X,Y,Z (0x3B..0x40) and gyro X,Y,Z (0x43..0x48)
  int16_t ax = read16(0x68, 0x3B);
  int16_t ay = read16(0x68, 0x3D);
  int16_t az = read16(0x68, 0x3F);
  int16_t gx = read16(0x68, 0x43);
  int16_t gy = read16(0x68, 0x45);
  int16_t gz = read16(0x68, 0x47);

  // Default sensitivity: accel ±2g => 16384 LSB/g, gyro ±250°/s => 131 LSB/°/s
  float ax_g = ax / 16384.0;
  float ay_g = ay / 16384.0;
  float az_g = az / 16384.0;
  float gx_dps = gx / 131.0;
  float gy_dps = gy / 131.0;
  float gz_dps = gz / 131.0;

  Serial.print("ACC (g): ");
  Serial.print(ax_g, 3); Serial.print(", ");
  Serial.print(ay_g, 3); Serial.print(", ");
  Serial.print(az_g, 3);
  Serial.print("  |  GYRO (°/s): ");
  Serial.print(gx_dps, 2); Serial.print(", ");
  Serial.print(gy_dps, 2); Serial.print(", ");
  Serial.println(gz_dps, 2);

  delay(500);
}