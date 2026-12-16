#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/jab.h>

#include <optional>

namespace puara_gestures::objects
{

class Jab1D_Avnd : public TimedProcess<Jab1D_Avnd>
{
public:
  halp_meta(name, "Jab")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_jab_1d_avnd")
  halp_meta(
      description,
      "Detects jabs on one axis of acceleration data. Output 1D is the range of the "
      "axis, signed by the direction of the jab, while the jab lasts. Jab sends one "
      "value when a jab starts: its strength, positive for a swing up and negative "
      "for a swing down.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "9444c79a-3e32-4c76-a755-019096fc4476")

  struct
  {
    struct : halp::val_port<"Acceleration 1D", float>
    {
      void update(Jab1D_Avnd& self) { self.pending = true; }
    } acceleration_1d;
    halp::knob_f32<"Threshold", halp::range{0.0, 50.0, 5.0}> threshold_param;
    halp::spinbox_i32<"Window (samples)", halp::range{2, 200, 10}> window;
    halp::spinbox_i32<"Min interval (ms)", halp::range{0, 10000, 0}> min_interval;
  } inputs;

  struct
  {
    halp::val_port<"Output 1D", float> output_1d{0.0f};
    halp::val_port<"Jab", std::optional<float>> jab;
  } outputs;

  void run(double time_ms);

  puara_gestures::Jab impl;
};

}
