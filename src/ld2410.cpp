// ld2410_sensor.cpp
#include "ld2410.h"
#include "coreiot.h"

// Đối tượng cảm biến dùng Serial1, bật debug
static MyLD2410 g_ld2410(Serial1, false);

// Prototype task


void LD2410_SensorInit()
{
    // Khởi tạo UART cho LD2410C
    Serial1.begin(LD2410_BAUD_RATE, SERIAL_8N1, LD2410_RX_PIN, LD2410_TX_PIN);

    Serial.println("LD2410C Sensor Test - RTOS Task (Pinned Core)");
    // Khởi tạo cảm biến
    if (g_ld2410.begin()) {
        Serial.println("Cảm biến LD2410C đã kết nối thành công!");
    } else {
        Serial.println("Không thể kết nối với cảm biến LD2410C.");
    }
}




void LD2410_Task(void *pvParameters)
{
    (void) pvParameters;

    for (;;) {
        // Kiểm tra dữ liệu mới từ cảm biến
        MyLD2410::Response response = g_ld2410.check();

        if (response == MyLD2410::DATA) {
            coreiot_publish("ld2410_presence", g_ld2410.presenceDetected() ? 1.0f : 0.0f);
            if (g_ld2410.presenceDetected()) {

                Serial.print("Có người trong phòng. \n ");

            } else {
                Serial.println("Không có người trong phòng.");
            }
        }


        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
