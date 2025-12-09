
#include "Servo.h"
#include <ESP32Servo.h>


Servo myServo;

void servo_init() {
  myServo.attach(SERVO_PIN); 
  myServo.write(0);

}

// Hàm mở cửa (servo quay đến 90 độ)
void openDoor() {
  for(int i = myServo.read() ;i < 90; i++){ // Bắt đầu từ vị trí hiện tại
    myServo.write(i);
    vTaskDelay(10);
  }

}

// Hàm đóng cửa (servo quay về 0 độ)
void closeDoor() {
  for(int i = myServo.read() ;i >= 0; i--){ // Bắt đầu từ vị trí hiện tại
    myServo.write(i);
    vTaskDelay(10);
  }

}