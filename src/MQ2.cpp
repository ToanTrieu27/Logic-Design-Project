#include "MQ2.h"
#include <Preferences.h>  // Bao gồm thư viện Preferences
#include "Servo.h"
#include "coreiot.h"
// Giá trị mặc định, bạn có thể chỉnh lại sau khi test thực tế
int GAS_THRESHOLD = 600;  // ADC 12-bit: 0–4095
const float RO_CLEAN_AIR_FACTOR = 9.83; // Giá trị R0 trong không khí sạch (từ datasheet MQ2)
const float CURVE_A = 574.25;           // Hằng số A (từ datasheet MQ2)
const float CURVE_B = -2.222;           // Hằng số B (từ datasheet MQ2)
#define RL_VALUE     10 // 10k Ohm
// Biến toàn cục
float R0 = 0.0;  // Giá trị R0 (sẽ được tính trong quá trình calibration)

// Khai báo đối tượng Preferences
Preferences preferences;

// Hàm tính PPM từ giá trị ADC cảm biến MQ2
float calculatePPM(int mq2Value) {
    // Chuyển ADC value thành điện áp
    float voltage = mq2Value * (3.3 / 4095.0);
    
    // Tính Rs trong điều kiện sạch
    float RS_air = (3.3 * RL_VALUE / voltage) - RL_VALUE;
    
    // Tính tỷ lệ Rs/R0
    float ratio = RS_air / R0;

    // Tính PPM từ công thức logarit
    float ppm = CURVE_A * pow(ratio, CURVE_B);
    return ppm;
}

// Hàm calibration cảm biến MQ2
void calibrateMQ2() {
    Serial.println("--- BAT DAU CALIBRATE ---");
    Serial.println("Vui long dam bao cam bien dang o khong khi sach!");
  
    float valTotal = 0;
    // Đọc 50 lần
    for(int i = 0; i < 50; i++) {
        int adcRaw = analogRead(MQ2_PIN);
        float voltage = adcRaw * (3.3 / 4095.0);
 
        // Tính Rs trong không khí sạch
        float RS_air = (3.3 * RL_VALUE / voltage) - RL_VALUE;
        valTotal += RS_air;
        delay(50);
    }
  
    float RS_air_avg = valTotal / 50.0;
  
    // Tính R0 mới
    R0 = RS_air_avg / RO_CLEAN_AIR_FACTOR;
  
    // QUAN TRỌNG: Lưu vào bộ nhớ Flash
    preferences.begin("gas-config", false);  // Bắt đầu vùng nhớ "gas-config"
    preferences.putFloat("r0", R0);  // Lưu giá trị R0 vào Flash
  
    Serial.print("Da luu R0 moi vao Flash: ");
    Serial.println(R0);
    Serial.println("-------------------------");

    preferences.end();  // Kết thúc vùng nhớ
}

void mq2_init() {
    pinMode(MQ2_PIN, INPUT);
    pinMode(MQ2_LED_GREEN_PIN, OUTPUT);
    pinMode(MQ2_LED_RED_PIN, OUTPUT);

    // Mặc định: an toàn -> xanh ON, đỏ OFF
    digitalWrite(MQ2_LED_GREEN_PIN, HIGH);
    digitalWrite(MQ2_LED_RED_PIN, LOW);
}

void mq2_task(void *pvParameters) {
    (void) pvParameters;

    // Đọc giá trị R0 từ bộ nhớ
    preferences.begin("gas-config", true);  // Bắt đầu vùng nhớ "gas-config"
    R0 = preferences.getFloat("r0", 0.0);  // Đọc giá trị R0 từ bộ nhớ

    if (R0 == 0.0) {
        Serial.println("R0 is not calibrated, performing calibration...");
        calibrateMQ2();  // Thực hiện hiệu chuẩn nếu R0 không có giá trị hợp lệ
    }
    preferences.end();  // Kết thúc vùng nhớ

    for (;;) {
        int mq2Value = analogRead(MQ2_PIN);

        // Tính toán PPM từ giá trị đọc được
        float ppm = calculatePPM(mq2Value);

        Serial.print("MQ2 value: ");
        Serial.print(mq2Value);
        Serial.print(" | PPM: ");
        Serial.println(ppm);
        coreiot_publish("gas_ppm", ppm);
        coreiot_publish("gas_adc", (float)mq2Value);

        if (ppm > 1000) {
       
            digitalWrite(MQ2_LED_GREEN_PIN, LOW);
            digitalWrite(MQ2_LED_RED_PIN, HIGH);

        } else {
         
            digitalWrite(MQ2_LED_GREEN_PIN, HIGH);
            digitalWrite(MQ2_LED_RED_PIN, LOW);
        }

   
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
