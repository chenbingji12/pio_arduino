#include <Arduino.h>
#include "mg90s.h"
#include "oled.h"
#include "camera.h"

void setup() {

  ServoInit();
  OledInit();
  CameraInit();

  ServoTaskBegin();
  OledTaskBegin();
  CameraTaskBegin();
}

void loop() {}
