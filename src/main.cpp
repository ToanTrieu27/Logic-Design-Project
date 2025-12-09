#include <Arduino.h>
#include "RFID.h"
#include "OledDisplay.h"
#include "DhtSensor.h"
#include "MQ2.h"
#include "FlameSensor.h"
#include "ld2410.h"
#include "light_sensor_task.h"
#include "Servo.h"
#include "coreiot.h"

void setup() {
    Serial.begin(115200);
    delay(300);

    coreiot_init();
    rfid_init();
    dht_init();
    oled_init();
    mq2_init();
    flame_init();
    LD2410_SensorInit();
    lightSensor_init();
    servo_init();
    Serial.println("Setup completed.");


     xTaskCreatePinnedToCore(
        rfid_task,
        "RFID_Task",
        4096,
        NULL,
        1,
        NULL,
        1   // Core 1
    );
    xTaskCreatePinnedToCore(
        mq2_task,          
        "MQ2_Task",        
        4096,              
        NULL,              
        1,                 
        NULL,    
        1               
    );
            xTaskCreatePinnedToCore(
        flame_task,          
        "FlameTask",        
        4096,                 
        nullptr,              
        1,                    
        nullptr,              
        1                     
    );
            xTaskCreatePinnedToCore(
        LD2410_Task,              
        "LD2410_Task",            
        4096,   
        nullptr,                  
        1,     
        nullptr,                  
        1      
    );

          xTaskCreatePinnedToCore(
    lightSensorTask,   
    "Light Sensor Task",
    2048,              
    NULL,            
    1,                  
    NULL,               
    1                  
  );
    




}
void loop() {
    coreiot_loop();
    vTaskDelay(3000);
}
