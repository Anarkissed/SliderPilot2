#pragma once
#include <Arduino.h>
#include <pins.h>

struct InputFrame {
  int8_t  encDetents = 0;
  bool    encPressed = false;
  bool    btnIO14Pressed = false;  // Button A on T-Display S3
  bool    btnBootPressed = false;  // Boot button
};

class Input {
public:
  void begin();
  InputFrame read();

private:
  static volatile int32_t _encTicks;
  static volatile uint8_t _encState;

  static void IRAM_ATTR isrEnc();
};