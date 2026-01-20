#include "Motor.h"

void Motor::begin(const Settings& s) {
  _invertDir = s.invertDir;

  pinMode((int)PIN_TMC_STEP, OUTPUT);
  pinMode((int)PIN_TMC_DIR,  OUTPUT);
  pinMode((int)PIN_TMC_EN,   OUTPUT);

  enable(cfg::DEFAULT_MOTOR_ENABLED);

  _tmcSerial.begin(cfg::TMC_UART_BAUD, SERIAL_8N1, (int)PIN_TMC_UART_RX, (int)PIN_TMC_UART_TX);

  static TMC2209Stepper driver(&_tmcSerial, cfg::TMC_R_SENSE, 0b00);

  driver.begin();
  driver.toff(4);
  driver.rms_current(s.rmsCurrentmA);
  driver.microsteps(cfg::DEFAULT_MICROSTEPS);
  driver.pwm_autoscale(cfg::DEFAULT_STEALTHCHOP);
  driver.en_spreadCycle(!cfg::DEFAULT_STEALTHCHOP);

  driver.TCOOLTHRS(0xFFFFF);
  driver.SGTHRS(s.sgthrs);

  setDirection(true);
}

void Motor::enable(bool on) {
  digitalWrite((int)PIN_TMC_EN, on ? LOW : HIGH);
}

void Motor::setDirection(bool forward) {
  bool dir = forward ^ _invertDir;
  digitalWrite((int)PIN_TMC_DIR, dir ? HIGH : LOW);
}

void Motor::stepPulse(uint16_t pulseUs, uint16_t gapUs) {
  digitalWrite((int)PIN_TMC_STEP, HIGH);
  delayMicroseconds(pulseUs);
  digitalWrite((int)PIN_TMC_STEP, LOW);
  delayMicroseconds(gapUs);
}

void Motor::jogSteps(int32_t steps, uint32_t stepDelayUs) {
  if (steps == 0) return;

  bool forward = steps > 0;
  setDirection(forward);

  int32_t n = labs(steps);
  for (int32_t i = 0; i < n; ++i) {
    stepPulse(cfg::DEFAULT_STEP_PULSE_US, (uint16_t)stepDelayUs);
  }
}

HomeResult Motor::homeBothEnds(uint8_t sgthrs, int32_t stallMin) {
  (void)stallMin;

  HomeResult r;
  // Placeholder “homing”: for now we just mark not ok.
  // We’ll wire real StallGuard-based homing once motor motion is confirmed stable.
  r.ok = false;
  r.travelSteps = 0;
  return r;
}