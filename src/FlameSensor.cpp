
#include "FlameSensor.h"
#include "Servo.h" 
#include <Arduino.h>
#include "coreiot.h"

bool g_fireDetected = false; 



void flame_init()
{

    analogReadResolution(12); 
    analogSetPinAttenuation(FLAME_SENSOR_PIN, ADC_11db); 

    pinMode(FLAME_SENSOR_PIN, INPUT);

    pinMode(FLAME_LED_PIN, OUTPUT); 
    digitalWrite(FLAME_LED_PIN, LOW); 

    Serial.println("Flame sensor initialized with ADC configuration.");
}

bool flame_read(int *adcValue)
{
    if (adcValue == nullptr)
        return false;

    int val = analogRead(FLAME_SENSOR_PIN);
    *adcValue = val;
    return true;
}

void flame_task(void *pvParameters)
{
    (void) pvParameters;

    Serial.println("Flame sensor task started (analog only)");
    
    while (true)
    {
        int adc = 0;
        if (flame_read(&adc))
        {

            coreiot_publish("flame_adc", (float)adc);
   
            bool fire = (adc < FLAME_THRESHOLD);
            
     
            g_fireDetected = fire; 


            Serial.print("[Flame] ADC=");
            Serial.print(adc);
            Serial.print(" | Fire=");
            Serial.println(fire ? "YES" : "NO");

        }

        vTaskDelay(pdMS_TO_TICKS(2000)); // Delay 200ms
    }
}