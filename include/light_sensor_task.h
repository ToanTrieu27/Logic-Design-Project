#ifndef LIGHT_SENSOR_TASK_H
#define LIGHT_SENSOR_TASK_H

#include <Arduino.h>


#define LIGHT_SENSOR_PIN 33 

#define LED_PIN 26


void lightSensorTask(void *pvParameters);
void lightSensor_init();

#endif
