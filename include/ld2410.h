// ld2410_sensor.h
#ifndef LD2410_SENSOR_H
#define LD2410_SENSOR_H

#include <Arduino.h>
#include "MyLD2410.h"


#define LD2410_RX_PIN 16
#define LD2410_TX_PIN 17

void LD2410_SensorInit();

void LD2410_Task(void *pvParameters);



#endif 
