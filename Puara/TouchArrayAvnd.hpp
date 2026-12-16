#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/touchArrayGestureDetector.h>

#include <vector>

namespace puara_gestures::objects
{

class TouchArrayAvnd : public TimedProcess<TouchArrayAvnd>
{
public:
  halp_meta(name, "Touch Array Gestures")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_touch_array_avnd")
  halp_meta(
      description,
      "Gestures on an array of touch sensors (capacitive stripes), given as a list "
      "with 1 for a touched stripe and 0 for a free one. The averages tell how much "
      "of the array, of its ends (2 stripes each) and of its middle is touched. "
      "Brush (signed) and Rub measure the movement of up to 3 touches. The list "
      "needs 4 stripes or more.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "9d09a014-1f61-4051-97e6-aa9971a616e9")

  static constexpr int max_touches = 3;
  static constexpr int edge_stripes = 2;

  struct
  {
    struct : halp::val_port<"Touch Array", std::vector<int>>
    {
      void update(TouchArrayAvnd& self) { self.pending = true; }
    } touch_array;
  } inputs;

  struct
  {
    halp::val_port<"Total Touch Avg", float> total_touch{0.0f};
    halp::val_port<"Top Touch Avg", float> top_touch{0.0f};
    halp::val_port<"Middle Touch Avg", float> middle_touch{0.0f};
    halp::val_port<"Bottom Touch Avg", float> bottom_touch{0.0f};
    halp::val_port<"Total Brush", float> total_brush{0.0f};
    halp::val_port<"Total Rub", float> total_rub{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::TouchArrayGestureDetector<max_touches, edge_stripes> impl;
};

}
