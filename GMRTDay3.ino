//SANGGA ARSA RADIN
//25/559192/TK/63116

#include <Wire.h>
#include <ESP32Servo.h>
#include <MPU6050_tockn.h>

MPU6050 mpu(Wire);

Servo s1, s2, s3, s4, s5;

#define PIR_PIN 32

int pos1 = 90, pos2 = 90, pos3 = 90, pos4 = 90, pos5 = 90; // Initial
int neutral = 90;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  mpu.begin();
  mpu.calcGyroOffsets(true);

  pinMode(PIR_PIN, INPUT);

  s1.attach(13);
  s2.attach(14);
  s3.attach(15);
  s4.attach(16);
  s5.attach(17);

  // Set Initial
  setAllServo(neutral);
}

void loop() {
  mpu.update();
  float roll  = mpu.getAngleX();
  float pitch = mpu.getAngleY();
  float yaw   = mpu.getAngleZ();
  int motion  = digitalRead(PIR_PIN);

  // ROLL CONTROL
  if (roll > 5) { 
    s1.write(neutral - 10);
    s2.write(neutral + 10);
  } 
  else if (roll < -5) {
    s1.write(neutral + 10);
    s2.write(neutral - 10);
  } 
  else {
    s1.write(neutral);
    s2.write(neutral);
  }

  //PITCH CONTROL
  if (pitch > 5) {
    s3.write(neutral + 10);
    s4.write(neutral + 10);
  } 
  else if (pitch < -5) {
    s3.write(neutral - 10);
    s4.write(neutral - 10);
  } 
  else {
    s3.write(neutral);
    s4.write(neutral);
  }

  //YAW CONTROL
  if (abs(yaw) > 10) {
    if (yaw > 0)
      s5.write(neutral + 15);
    else
      s5.write(neutral - 15);

    delay(1000); // diam 1 detik
    s5.write(neutral);
  }

  //PIR DETECTION
  if (motion == HIGH) {
    Serial.println("Motion detected!");
    setAllServo(45);
    delay(500);
    setAllServo(neutral);
    delay(500);
  }

  delay(50);
}

void setAllServo(int pos) {
  s1.write(pos);
  s2.write(pos);
  s3.write(pos);
  s4.write(pos);
  s5.write(pos);
}
