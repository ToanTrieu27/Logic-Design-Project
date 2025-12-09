// ServoControl.h
#ifndef SERVOCONTROL_H
#define SERVOCONTROL_H

#include <ESP32Servo.h>  // Thư viện Servo

// Định nghĩa chân điều khiển servo
#define SERVO_PIN 32  // Chân GPIO18

// Khai báo đối tượng Servo
extern Servo myServo;
void servo_init();
// Hàm điều khiển mở cửa
void openDoor();

// Hàm điều khiển đóng cửa
void closeDoor();

#endif
