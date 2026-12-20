// SPDX-License-Identifier: GPL-3.0-only
#include <Watchy.h>
#include "collection.h"

RTC_DATA_ATTR uint8_t selection = 0;
class Gallery : public Watchy {
public:
  using Watchy::Watchy;
  void drawWatchFace() override {
    int percent = 0;
    if (selection == 3) {
      int raw = int((getBatteryVoltage() - 3.3f) * 111.11f);
      percent = raw < 0 ? 0 : raw > 100 ? 100 : raw;
    }
    norulab::Collection<decltype(display)> face(display);
    face.render(selection, currentTime.Hour, currentTime.Minute,
                (currentTime.Wday + 6) % 7, currentTime.Day, percent);
  }
  void handleButtonPress() override {
    auto wake = esp_sleep_get_ext1_wakeup_status();
    if(guiState == WATCHFACE_STATE && (wake == UP_BTN_MASK || wake == DOWN_BTN_MASK)){
      selection = norulab::move(selection, wake == DOWN_BTN_MASK);
      RTC.read(currentTime);
      showWatchFace(false);
      return;
    }
    Watchy::handleButtonPress();
  }
};

watchySettings settings{};
Gallery watch(settings);
void setup(){
#ifdef NORULAB_OFFLINE
  watch.init(__DATE__ " " __TIME__);
#else
  watch.settings.ntpServer = "pool.ntp.org";
  watch.init();
#endif
}
void loop(){}
