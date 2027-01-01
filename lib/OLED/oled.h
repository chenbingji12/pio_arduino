#pragma once
#include <Arduino.h>

// SSD1306 128x64 (1-bit), I2C0 0x3C @400kHz, SDA=GPIO13 SCL=GPIO17
// 参照 zhizhu-pinmap.md：DISPLAY_MIRROR_X/Y = true -> 0xA1 / 0xC8
#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_ADDR       0x3C
#define OLED_CLK_HZ     400000UL
#define OLED_SDA        13
#define OLED_SCL        17

class Oled {
  public:
    void attach(uint8_t sda, uint8_t scl, uint8_t addr = OLED_ADDR);
    void clear();
    void drawPixel(uint8_t x, uint8_t y, bool on);
    void drawChar(uint8_t x, uint8_t y, char c);
    void print(uint8_t x, uint8_t y, const char *s);
    void display();

  private:
    uint8_t _addr = OLED_ADDR;
    uint8_t _buffer[OLED_WIDTH * OLED_HEIGHT / 8];  // 1024 B, page mode
    void _cmd(uint8_t c);
};

void OledInit();
void OledTaskBegin();
