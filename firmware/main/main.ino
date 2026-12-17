//Main (esp32 devkit) code
//AI assisted, I dont have components so cant test code
#include <Wire.h>

#define MPU 0x68
#define M1_R 25
#define M1_L 26
#define M2_R 27
#define M2_L 14

float Kp = 20, Ki = 0, Kd = 0.8;
float target = 0;
float angle = 0, integral = 0, lastErr = 0;
float gyroBias = 0;
unsigned long last;

void motor(int rpin, int lpin, int speed) {
  speed = constrain(speed, -255, 255);
  ledcWrite(rpin, speed > 0 ? speed : 0);
  ledcWrite(lpin, speed < 0 ? -speed : 0);
}

void drive(int speed) {
  motor(M1_R, M1_L, speed);
  motor(M2_R, M2_L, -speed);
}

void readMPU(float &accAngle, float &gyroRate) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14);
  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();
  Wire.read(); Wire.read();
  int16_t gx = Wire.read() << 8 | Wire.read();
  accAngle = atan2((float)ay, (float)az) * 57.2958;
  gyroRate = gx / 131.0;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  Wire.setClock(400000);
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  int pins[] = {M1_R, M1_L, M2_R, M2_L};
  for (int p : pins) ledcAttach(p, 20000, 8);

  delay(2000);
  float a, g, sum = 0;
  for (int i = 0; i < 200; i++) {
    readMPU(a, g);
    sum += g;
    delay(5);
  }
  gyroBias = sum / 200;
  readMPU(angle, g);
  last = micros();
}

void loop() {
  unsigned long now = micros();
  float dt = (now - last) / 1e6;
  last = now;

  float accAngle, gyroRate;
  readMPU(accAngle, gyroRate);
  gyroRate -= gyroBias;
  angle = 0.98 * (angle + gyroRate * dt) + 0.02 * accAngle;

  if (abs(angle) > 35) {
    drive(0);
    integral = 0;
    return;
  }

  float err = target - angle;
  integral = constrain(integral + err * dt, -50, 50);
  float deriv = (err - lastErr) / dt;
  lastErr = err;

  drive((int)(Kp * err + Ki * integral + Kd * deriv));
  delay(5);
}
