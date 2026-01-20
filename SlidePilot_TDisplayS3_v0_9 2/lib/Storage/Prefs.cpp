#include "Prefs.h"
#include <Preferences.h>

static Preferences gPrefs;

void Prefs::load(Settings& s, HomingData& h) {
  gPrefs.begin("slidepilot", true);
  gPrefs.getBytes("settings", &s, sizeof(Settings));
  gPrefs.getBytes("homing", &h, sizeof(HomingData));
  gPrefs.end();
}

void Prefs::save(const Settings& s, const HomingData& h) {
  gPrefs.begin("slidepilot", false);
  gPrefs.putBytes("settings", &s, sizeof(Settings));
  gPrefs.putBytes("homing", &h, sizeof(HomingData));
  gPrefs.end();
}