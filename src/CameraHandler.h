#ifndef CameraHandler_h
#define CameraHandler_h
#include "esp_camera.h"
#include  <Arduino.h>

class CameraHandler {
  public:
    static bool initCamera();
};

#endif