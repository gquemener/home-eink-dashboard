#pragma once

#include <cstdio>
#include <map>
#include <string>

#include "esphome/components/display/display.h"
#include "esphome/core/color.h"
#include "esphome/core/time.h"
#include "trash_schedule.h"

namespace dash {

// The Spectra 6 inks of the reTerminal E1002. The driver maps any other color to the nearest of these.
static const esphome::Color RED(255, 0, 0);
static const esphome::Color BLUE(0, 0, 255);
static const esphome::Color YELLOW(255, 255, 0);
static const esphome::Color GREEN(0, 255, 0);

// The layout draws with COLOR_ON as ink and COLOR_OFF as paper, but color displays (the E1002 driver
// and the SDL window alike) take COLOR_ON as white and COLOR_OFF as black. This view sits between
// the layout and the display and swaps those two; the inks above pass through unchanged.
class PaperView : public esphome::display::Display {
 public:
  explicit PaperView(esphome::display::Display &target) : target_(target) {}

  void draw_pixel_at(int x, int y, esphome::Color color) override { this->target_.draw_pixel_at(x, y, paper(color)); }
  void fill(esphome::Color color) override { this->target_.fill(paper(color)); }
  esphome::display::DisplayType get_display_type() override { return esphome::display::DISPLAY_TYPE_COLOR; }
  void update() override {}

 protected:
  int get_width_internal() override { return this->target_.get_width(); }
  int get_height_internal() override { return this->target_.get_height(); }

  static esphome::Color paper(esphome::Color color) {
    if (color == esphome::display::COLOR_ON)
      return esphome::Color(0, 0, 0);
    if (color == esphome::display::COLOR_OFF)
      return esphome::Color(255, 255, 255);
    return color;
  }

  esphome::display::Display &target_;
};

// Indexed by ESPTime::day_of_week - 1 (1 = Sunday).
static const char *const WEEKDAYS_SHORT[] = {"dim", "lun", "mar", "mer", "jeu", "ven", "sam"};
static const char *const WEEKDAYS_LONG[] = {"Dimanche", "Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi"};
static const char *const MONTHS[] = {"janvier", "février", "mars",      "avril",   "mai",      "juin",
                                     "juillet", "août",    "septembre", "octobre", "novembre", "décembre"};

// Minutes after midnight, local time. 11:30 catches tomorrow's Tempo color, 19:00 the bins to put out.
static const int REFRESH_SLOTS[] = {7 * 60, 11 * 60 + 30, 19 * 60};

inline esphome::ESPTime shift_days(const esphome::ESPTime &time, int days) {
  return esphome::ESPTime::from_epoch_local(time.timestamp + days * 86400);
}

inline std::string iso_date(const esphome::ESPTime &time) {
  char buffer[11];
  snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", time.year, time.month, time.day_of_month);
  return buffer;
}

// Wi-Fi signal as 1 to 4 bars: under -80 dBm a deep-sleep wake-up often fails to connect in time.
inline int wifi_level(float rssi) {
  if (rssi >= -67)
    return 4;
  if (rssi >= -75)
    return 3;
  if (rssi >= -80)
    return 2;
  return 1;
}

inline int date_key(int year, int month, int day) { return year * 10000 + month * 100 + day; }

inline int date_key(const esphome::ESPTime &time) { return date_key(time.year, time.month, time.day_of_month); }

inline uint32_t ms_until_next_refresh(const esphome::ESPTime &now) {
  if (!now.is_valid())
    return 15 * 60 * 1000;
  const int minute_of_day = now.hour * 60 + now.minute;
  // A wake-up a little before its slot (RTC drift) must not schedule that same slot again.
  const int margin = 5;
  for (int slot : REFRESH_SLOTS) {
    if (slot > minute_of_day + margin)
      return ((slot - minute_of_day) * 60 - now.second) * 1000u;
  }
  return ((24 * 60 - minute_of_day + REFRESH_SLOTS[0]) * 60 - now.second) * 1000u;
}

inline const char *trash_on(const esphome::ESPTime &day) {
  const int key = date_key(day);
  for (const auto &collection : TRASH_SCHEDULE) {
    if (date_key(collection.year, collection.month, collection.day) == key)
      return collection.bins;
  }
  return nullptr;
}

inline bool trash_schedule_expired(const esphome::ESPTime &today) {
  const auto &last = TRASH_SCHEDULE[sizeof(TRASH_SCHEDULE) / sizeof(TRASH_SCHEDULE[0]) - 1];
  return date_key(last.year, last.month, last.day) < date_key(today);
}

}  // namespace dash
