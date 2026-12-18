#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/spin.h>

namespace puara_gestures::objects
{

class SpinAvnd : public TimedProcess<SpinAvnd>
{
public:
  halp_meta(name, "Spin")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_spin")
  halp_meta(
      description,
      "Counts the turns of a device around one axis, from the rate of a gyroscope. "
      "Angle adds up the rotation in the unit of the rate (degrees for a rate in "
      "degrees per second). Revolution is a full turn in that unit. A rate within "
      "Deadzone counts as 0, which keeps the drift low. Reset sets the angle back to "
      "0.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "202c7219-c85d-4364-b7e8-2927b5ef6908")

  struct
  {
    struct : halp::val_port<"Rate", float>
    {
      void update(SpinAvnd& self) { self.pending = true; }
    } rate;
    halp::spinbox_f32<"Revolution", halp::range{0.001, 100000.0, 360.0}> revolution;
    halp::spinbox_f32<"Deadzone", halp::range{0.0, 100000.0, 0.0}> deadzone;
    halp::impulse_button<"Reset"> reset;
  } inputs;

  struct
  {
    halp::val_port<"Velocity", float> velocity{0.0f};
    halp::val_port<"Angle", float> angle{0.0f};
    halp::val_port<"Revolutions", float> revolutions{0.0f};
    halp::val_port<"Turns", int> turns{0};
    halp::val_port<"Direction", int> direction{0};
  } outputs;

  void run(double time_ms);

  puara_gestures::Spin impl;
};

}
