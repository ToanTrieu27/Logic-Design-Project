#include "OledDisplay.h"

// Khởi tạo đối tượng OLED SH1106 (I2C, HW I2C, không dùng chân reset)
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void oled_init() {
    // Khởi tạo I2C với chân custom
    Wire.begin(I2C_SDA, I2C_SCL);

    oled.begin();
    oled.clearBuffer();
    oled.setFont(u8g2_font_6x10_tf);

    oled.drawStr(0, 10, "RC522 Ready!");
    oled.drawStr(0, 22, "Hay dua the vao");
    oled.sendBuffer();
}

void oled_show_uid(const char *uidStr) {
    oled.clearBuffer();
    oled.setFont(u8g2_font_6x10_tf);

    oled.drawStr(0, 10, "ACCESS GRANTED");
    oled.drawStr(0, 24, "UID:");
    oled.drawStr(0, 38, uidStr);

    oled.sendBuffer();
}

void oled_show_temp_hum(float temperature, float humidity) {
    char line1[24];
    char line2[24];

    snprintf(line1, sizeof(line1), "Temp: %.1f C", temperature);
    snprintf(line2, sizeof(line2), "Hum : %.1f %%", humidity);

    oled.clearBuffer();
    oled.setFont(u8g2_font_6x10_tf);

    oled.drawStr(0, 10, "Environment:");
    oled.drawStr(0, 26, line1);
    oled.drawStr(0, 38, line2);

    oled.sendBuffer();
}

void oled_show_error(const char *errorMsg) {
    oled.clearBuffer();
    oled.setFont(u8g2_font_6x10_tf);

    oled.drawStr(0, 10, "Error:");
    oled.drawStr(0, 24, errorMsg); 

    oled.sendBuffer();
}