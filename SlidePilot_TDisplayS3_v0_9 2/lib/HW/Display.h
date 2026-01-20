#pragma once
#include <Arduino.h>
#include <pins.h>

#if __has_include(<LovyanGFX.hpp>)
  #include <LovyanGFX.hpp>
  #include "LGFX_TDisplayS3.h"
#else
  #ifndef TFT_BLACK
    #define TFT_BLACK 0x0000
  #endif
  class LGFX {
  public:
    void init() {}
    void setRotation(int) {}
    void setBrightness(uint8_t) {}
    void fillScreen(uint16_t) {}
    int32_t width() const { return 320; }
    int32_t height() const { return 170; }
  };
#endif

class Display {
public:
  void begin();
  void setBacklight(uint8_t duty255);
  LGFX& gfx();

private:
  LGFX _lcd;
};