#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/breath.h>

#include <optional>

namespace puara_gestures::objects
{

class BreathAvnd : public TimedProcess<BreathAvnd>
{
public:
  halp_meta(name, "Breath")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_breath")
  halp_meta(
      description,
      "Follows a breath sensor. Level is the smoothed pressure, with separate "
      "coefficients for the attack and the release (0 to 1, applied at each "
      "message). Onset and End fire when the level crosses On threshold and Off "
      "threshold. Tongue fires on a sharp rise while blowing. Polarity tells blowing "
      "(1) from drawing (-1).")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "88f955c0-dd6b-4f3e-80aa-030211e3945d")

  struct
  {
    struct : halp::val_port<"Pressure", float>
    {
      void update(BreathAvnd& self) { self.pending = true; }
    } pressure;
    halp::knob_f32<"Attack", halp::range{0.0, 1.0, 0.7}> attack;
    halp::knob_f32<"Release", halp::range{0.0, 1.0, 0.2}> release;
    halp::knob_f32<"On threshold", halp::range{0.0, 1.0, 0.1}> on_threshold;
    halp::knob_f32<"Off threshold", halp::range{0.0, 1.0, 0.05}> off_threshold;
    halp::knob_f32<"Articulation", halp::range{0.0, 1.0, 0.15}> articulation;
    halp::knob_f32<"Deadzone", halp::range{0.0, 1.0, 0.0}> deadzone;
  } inputs;

  struct
  {
    halp::val_port<"Level", float> level{0.0f};
    halp::val_port<"Velocity", float> velocity{0.0f};
    halp::val_port<"Blowing", bool> blowing{false};
    halp::val_port<"Polarity", int> polarity{0};
    halp::val_port<"Onset", std::optional<float>> onset;
    halp::val_port<"End", std::optional<float>> end;
    halp::val_port<"Tongue", std::optional<float>> tongue;
  } outputs;

  void run(double time_ms);

  puara_gestures::Breath impl;
};

}
