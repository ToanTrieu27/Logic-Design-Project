#ifndef MQ2_H
#define MQ2_H

#include <ESP32Servo.h>  
#include <Arduino.h>


#define MQ2_PIN        34      
#define MQ2_LED_GREEN_PIN  26     
#define MQ2_LED_RED_PIN    25      

extern int GAS_THRESHOLD;

void mq2_init();

void mq2_task(void *pvParameters);

void openDoor();
void closeDoor();

void calibrateMQ2();
float calculatePPM(int mq2Value);

#endif
