#include "App.h"
#include <config_defaults.h>

void App::begin() {
  Serial.begin(cfg::SERIAL_BAUD);
  delay(200);
  Serial.println("[App] begin()");

  _prefs.load(_settings, _home);

  _display.begin();
  _input.begin();
  _as5600.begin(PIN_I2C_SDA, PIN_I2C_SCL, cfg::I2C_FREQ_HZ);
  _motor.begin(_settings);

  Serial.printf("[SET] testingMode=%d invertDir=%d rms=%u sgthrs=%u\n",
                (int)_settings.testingMode,
                (int)_settings.invertDir,
                (unsigned)_settings.rmsCurrentmA,
                (unsigned)_settings.sgthrs);
}

void App::tick() {
  InputFrame in = _input.read();

  // Live AS5600
  int32_t asTicks = _as5600.readMultiTurnTicks();
  Serial.printf("[tick] det=%d enc=%d A=%d BOOT=%d as=%ld\n",
                (int)in.encDetents,
                (int)in.encPressed,
                (int)in.btnIO14Pressed,
                (int)in.btnBootPressed,
                (long)asTicks);

  // FAST: encoder detents jog the motor in testing mode
  if (_settings.testingMode && in.encDetents != 0) {
    const int32_t stepsPerDetent = 50;   // adjust freely
    const uint32_t stepDelayUs   = 800;  // adjust freely
    _motor.jogSteps((int32_t)in.encDetents * stepsPerDetent, stepDelayUs);
  }

  // Encoder press toggles invertDir (and saves) so you can flip direction instantly
  if (_settings.testingMode && in.encPressed) {
    _settings.invertDir = !_settings.invertDir;
    _prefs.save(_settings, _home);
    Serial.printf("[SET] invertDir=%d (saved)\n", (int)_settings.invertDir);
    delay(250);
  }

  // Button A toggles testing mode (and saves)
  if (in.btnIO14Pressed) {
    _settings.testingMode = !_settings.testingMode;
    _prefs.save(_settings, _home);
    Serial.printf("[SET] testingMode=%d (saved)\n", (int)_settings.testingMode);
    delay(250);
  }

  // Boot button: attempt homing when NOT testing (for later)
  if (in.btnBootPressed && !_settings.testingMode) {
    Serial.println("[HOME] start");
    HomeResult r = _motor.homeBothEnds(_settings.sgthrs, cfg::DEFAULT_STALL_SG_RESULT);
    Serial.printf("[HOME] ok=%d travel=%ld\n", (int)r.ok, (long)r.travelSteps);
    if (r.ok) {
      _home.valid = true;
      _home.totalTravelSteps = r.travelSteps;
      _prefs.save(_settings, _home);
    }
    delay(300);
  }

  delay(5);
}