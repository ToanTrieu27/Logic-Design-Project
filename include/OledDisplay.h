#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

// -------------------------
// Define chân I2C cho OLED SH1106
// -------------------------
#define I2C_SDA     21
#define I2C_SCL     22


extern U8G2_SH1106_128X64_NONAME_F_HW_I2C oled;

// Khởi tạo OLED
void oled_init();

// Hiển thị chuỗi UID lên màn hình
void oled_show_uid(const char *uidStr);

// Hiển thị nhiệt độ & độ ẩm
void oled_show_temp_hum(float temperature, float humidity);

void oled_show_error(const char *errorMsg);
#endif
