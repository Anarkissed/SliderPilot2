#pragma once
#include <Arduino.h>
#include <pins.h>
#include <TMCStepper.h>
#include <config_defaults.h>
#include "Storage/Prefs.h"

struct HomeResult {
  bool ok = false;
  int32_t travelSteps = 0;
};

class Motor {
public:
  void begin(const Settings& s);
  void enable(bool on);
  void setDirection(bool forward);
  void jogSteps(int32_t steps, uint32_t stepDelayUs);
  HomeResult homeBothEnds(uint8_t sgthrs, int32_t stallMin);

private:
  HardwareSerial& _tmcSerial = Serial1;
  bool _invertDir = cfg::DEFAULT_MOTOR_DIR_INVERT;

  void stepPulse(uint16_t pulseUs = cfg::DEFAULT_STEP_PULSE_US, uint16_t gapUs = cfg::DEFAULT_STEP_PULSE_US);
};