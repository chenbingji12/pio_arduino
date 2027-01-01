#pragma once
#include <Arduino.h>
#include "esp_camera.h"

// GC0308 DVP 8-bit, XCLK 8MHz (由 ESP32-S3 LCD_CAM 输出，不占用 LEDC)
// 引脚与参数参照 zhizhu-pinmap.md 第 2 节
void CameraInit();
void CameraTaskBegin();
