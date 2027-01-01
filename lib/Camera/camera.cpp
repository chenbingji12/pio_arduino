#include "camera.h"

// GC0308 引脚分配（zhizhu-pinmap.md）
#define CAM_PIN_PWDN    0
#define CAM_PIN_RESET   -1     // RESET 未连接，由软件复位
#define CAM_PIN_XCLK    47
#define CAM_PIN_SIOC    4      // SCCB 时钟（I2C1，独立于 OLED 的 I2C0）
#define CAM_PIN_SIOD    8      // SCCB 数据
#define CAM_PIN_D7      45     // strapping 引脚
#define CAM_PIN_D6      48
#define CAM_PIN_D5      14
#define CAM_PIN_D4      10
#define CAM_PIN_D3      41
#define CAM_PIN_D2      39
#define CAM_PIN_D1      42
#define CAM_PIN_D0      11
#define CAM_PIN_VSYNC   18
#define CAM_PIN_HREF    20     // 与 USB D+ 共用
#define CAM_PIN_PCLK    21

static camera_config_t cam_cfg = {
  .pin_pwdn       = CAM_PIN_PWDN,
  .pin_reset      = CAM_PIN_RESET,
  .pin_xclk       = CAM_PIN_XCLK,
  .pin_sccb_sda   = CAM_PIN_SIOD,
  .pin_sccb_scl   = CAM_PIN_SIOC,
  .pin_d7 = CAM_PIN_D7, .pin_d6 = CAM_PIN_D6,
  .pin_d5 = CAM_PIN_D5, .pin_d4 = CAM_PIN_D4,
  .pin_d3 = CAM_PIN_D3, .pin_d2 = CAM_PIN_D2,
  .pin_d1 = CAM_PIN_D1, .pin_d0 = CAM_PIN_D0,
  .pin_vsync      = CAM_PIN_VSYNC,
  .pin_href       = CAM_PIN_HREF,
  .pin_pclk       = CAM_PIN_PCLK,
  .xclk_freq_hz   = 8000000,
  // ESP32-S3 上 ledc_timer / ledc_channel 被忽略，零初始化即可
  .pixel_format   = PIXFORMAT_RGB565,
  .frame_size     = FRAMESIZE_QVGA,   // 320x240
  .fb_count       = 1,
  .fb_location    = CAMERA_FB_IN_PSRAM,
  .grab_mode      = CAMERA_GRAB_WHEN_EMPTY
};

void CameraInit() {
  esp_err_t err = esp_camera_init(&cam_cfg);
  Serial.printf("[Camera] esp_camera_init: %s (0x%x)\n", esp_err_to_name(err), err);
  if (err != ESP_OK) return;
  sensor_t *s = esp_camera_sensor_get();
  if (s) {
    Serial.printf("[Camera] PID=0x%04x (expect 0x009b for GC0308), addr=0x%02x\n",
                  (unsigned)s->id.PID, (unsigned)s->slv_addr);
  }
}

void CameraTask(void *pvParameters) {
  for (;;) {
    camera_fb_t *fb = esp_camera_fb_get();
    if (fb) {
      uint16_t px = (fb->buf[1] << 8) | fb->buf[0];   // RGB565 左上角像素
      Serial.printf("[Camera] %ux%u len=%u px=0x%04x freePSRAM=%u\n",
                    (unsigned)fb->width, (unsigned)fb->height, (unsigned)fb->len,
                    (unsigned)px, (unsigned)ESP.getFreePsram());
      esp_camera_fb_return(fb);   // 必须归还，否则第二次抓帧会阻塞
    } else {
      Serial.println("[Camera] fb_get failed");
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void CameraTaskBegin() {
  xTaskCreatePinnedToCore(CameraTask, "CameraTask", 8192, NULL, 1, NULL, 1);
}
