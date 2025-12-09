// RFID.h
#ifndef RFID_H
#define RFID_H

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>  // Thêm thư viện Servo
#include "Servo.h"  // Bao gồm file ServoControl.h

// -------------------------
// Define toàn bộ chân SPI + RC522
// -------------------------
#define SPI_SCK     18
#define SPI_MISO    19
#define SPI_MOSI    23
#define SPI_SS      5
#define RFID_RST    27

#define RFID_LED_RED_PIN    12 // GPIO cho LED đỏ
#define RFID_LED_GREEN_PIN  14  // GPIO cho LED xanh

// Biến RC522 dùng chung
extern MFRC522 rfid;

// Hàm RFID thường (không class/struct)
void rfid_init();
bool rfid_isCardPresent();
void rfid_printUid();
bool is_valid_uid(const char *uid);
// Hàm task FreeRTOS
void rfid_task(void *pvParameters);

#endif
