// RFID.cpp
#include "RFID.h"
#include "Servo.h"  // Bao gồm file ServoControl.h
#include "OledDisplay.h"
#include <DhtSensor.h>
#include "GlobalCrypto.h"
#include <coreiot.h>
MFRC522 rfid(SPI_SS, RFID_RST);

// Mảng các UID hợp lệ
const char *validUids[] = {
    "0B:D5:4B:06",
    "61:6A:A4:17",
};

const size_t validUidCount = sizeof(validUids) / sizeof(validUids[0]);

void rfid_init() {
    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SPI_SS);
    rfid.PCD_Init();
    
    // Khởi tạo chân LED
    pinMode(RFID_LED_RED_PIN, OUTPUT);
    pinMode(RFID_LED_GREEN_PIN, OUTPUT);
    
    // Tắt cả 2 LED khi khởi động
    digitalWrite(RFID_LED_RED_PIN, LOW);
    digitalWrite(RFID_LED_GREEN_PIN, LOW);
}

bool rfid_isCardPresent() {
    if (!rfid.PICC_IsNewCardPresent()) return false;
    if (!rfid.PICC_ReadCardSerial())   return false;
    return true;
}

// Chuyển UID thành chuỗi "XX:XX:XX..."
void rfid_getUidString(char *buffer, size_t bufferSize) {
    char *p = buffer;
    const char hex[] = "0123456789ABCDEF";

    for (byte i = 0; i < rfid.uid.size; i++) {
        if ((size_t)(p - buffer) + 3 >= bufferSize) { // tránh tràn
            break;
        }
        if (i > 0) {
            *p++ = ':';
        }
        uint8_t v = rfid.uid.uidByte[i];
        *p++ = hex[v >> 4];
        *p++ = hex[v & 0x0F];
    }
    *p = '\0';
}

// Kiểm tra UID có hợp lệ hay không
bool is_valid_uid(const char *uid) {
    for (size_t i = 0; i < validUidCount; i++) {
        if (strcmp(uid, validUids[i]) == 0) {
            return true;  // UID hợp lệ
        }
    }
    return false;  // UID không hợp lệ
}


void rfid_task(void *pvParameters) {
    (void) pvParameters;

    char  uidStr[40];
    float temperature = 0.0;
    float humidity = 0.0;

    static unsigned long lastDhtTime = 0;
    const unsigned long dhtInterval = 2000; // Đọc DHT mỗi 2 giây
    while (true) {
        // Kiểm tra thẻ mỗi 200ms thay vì mỗi lần vòng lặp
        if (rfid_isCardPresent()) {
            Serial.println("The hien the RFID!");
            String uidObj = "";
            for(byte i = 0; i < rfid.uid.size; i++) {
                uidObj += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
                uidObj += String(rfid.uid.uidByte[i], HEX);
            }
            uidObj.toUpperCase();
            String payload = "RFID UID: " + uidObj;
            std::vector<uint8_t> encrypted = globalCrypto.encryptString(payload);

            Serial.print("Plaintext: ");
            Serial.println(payload);
            Serial.print("Encrypted: ");
            for(uint8_t b : encrypted) {
                Serial.print(b, HEX);
            }
            Serial.println();

            rfid_getUidString(uidStr, sizeof(uidStr));

            Serial.print("UID: ");
            Serial.println(uidStr);
            oled_show_uid(uidStr);  // Hiển thị UID trên OLED
            coreiot_publish("rfid_uid", String(uidStr));
            // Kiểm tra xem UID có hợp lệ không
            if (is_valid_uid(uidStr)) {
                Serial.println("UID hợp lệ!");


                digitalWrite(RFID_LED_GREEN_PIN, HIGH);
                digitalWrite(RFID_LED_RED_PIN, LOW);

                openDoor();
                vTaskDelay(pdMS_TO_TICKS(5000)); 
                closeDoor();
                Serial.println("Cua da dong.");

    
                digitalWrite(RFID_LED_GREEN_PIN, LOW);  
            } else {
                
                Serial.println("UID không hợp lệ!");
                oled_show_error("Access Denied");
            
                digitalWrite(RFID_LED_GREEN_PIN, LOW);
                digitalWrite(RFID_LED_RED_PIN, HIGH);

          
                vTaskDelay(pdMS_TO_TICKS(2000)); 
                digitalWrite(RFID_LED_RED_PIN, LOW);  
            }

            // Kết thúc giao tiếp với thẻ
            rfid.PICC_HaltA();
            rfid.PCD_StopCrypto1();

            // Giữ màn UID 1s rồi quay lại hiển thị DHT
            vTaskDelay(pdMS_TO_TICKS(1000));  // Giảm tải CPU
        } else {
            if(millis() - lastDhtTime > dhtInterval) {
                // Cập nhật nhiệt độ và độ ẩm mỗi 2 giây
                lastDhtTime = millis();
            }
            // Nếu không có thẻ, hiển thị nhiệt độ và độ ẩm
            if (dht_read(&temperature, &humidity)) {  // Kiểm tra đọc cảm biến DHT thành công
                coreiot_publish("temperature", temperature);
                coreiot_publish("humidity", humidity);
                String dhtPayload = "DHT Data -> Temp: " +String(temperature, 1) + " C, Hum: " + String(humidity, 1) + " %";
                std::vector<uint8_t> encryptedDht = globalCrypto.encryptString(dhtPayload);
                Serial.print("DHT Plaintext: ");
                Serial.println(dhtPayload);
                Serial.print("DHT Encrypted: ");
                for(uint8_t b : encryptedDht) {
                    Serial.print(b, HEX);
                }
                Serial.println();
                oled_show_temp_hum(temperature, humidity);  // Hiển thị nhiệt độ và độ ẩm trên OLED
            } else {
                oled_show_error("Failed to read DHT");
            }
            vTaskDelay(pdMS_TO_TICKS(200)); // Delay thêm chút thời gian, giảm tải CPU
        }
    }
}