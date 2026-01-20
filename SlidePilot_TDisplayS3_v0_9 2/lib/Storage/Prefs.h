#pragma once
#include <Arduino.h>

struct Settings {
  bool     testingMode   = true;
  bool     invertDir     = false;   // NEW
  uint16_t rmsCurrentmA  = 800;
  uint8_t  sgthrs        = 70;
};

struct HomingData {
  bool     valid            = false;
  bool     homedLeft        = false;
  bool     homedRight       = false;
  int32_t  totalTravelSteps = 0;
};

class Prefs {
public:
  void load(Settings& s, HomingData& h);
  void save(const Settings& s, const HomingData& h);
};