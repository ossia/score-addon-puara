#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/brushRub.h>

namespace puara_gestures::objects
{

class BrushRubAvnd : public TimedProcess<BrushRubAvnd>
{
public:
  halp_meta(name, "Brush Rub")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_brush_rub")
  halp_meta(
      description,
      "Measures the movement of one touch position. Brush is signed (the direction "
      "of the movement) and Rub is the amount of movement in any direction. Both "
      "leak back to 0. A change of more than 1 between two messages counts as a new "
      "touch, so choose a unit where a fast movement stays below 1 per message.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "22b89912-bdf4-48b1-a589-6c2d9a8e48db")

  struct
  {
    struct : halp::val_port<"Position", float>
    {
      void update(BrushRubAvnd& self) { self.pending = true; }
    } position;
  } inputs;

  struct
  {
    halp::val_port<"Brush", float> brush{0.0f};
    halp::val_port<"Rub", float> rub{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::BrushRubDetector impl;
};

}
