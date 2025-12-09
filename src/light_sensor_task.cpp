#include "light_sensor_task.h"
#include "coreiot.h"

void lightSensor_init() {
  pinMode(LED_PIN, OUTPUT);  
}

void lightSensorTask(void *pvParameters) {
  while (1) {

    int lightValue = analogRead(LIGHT_SENSOR_PIN);

    Serial.print("Light value: ");
    Serial.println(lightValue);
    coreiot_publish("light_value", (float)lightValue);

    if (lightValue > 3000) {
      digitalWrite(LED_PIN, HIGH); 

    } else if (lightValue < 1500) {
      digitalWrite(LED_PIN, LOW);   
    }


    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}
