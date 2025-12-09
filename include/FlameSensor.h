#ifndef FLAME_SENSOR_H
#define FLAME_SENSOR_H

#include <Arduino.h>

#define FLAME_SENSOR_PIN   39
#define FLAME_LED_PIN      2 

#define FLAME_THRESHOLD    3000
extern bool g_fireDetected;

void flame_init();


bool flame_read(int *adcValue);

void flame_task(void *pvParameters);

#endif
