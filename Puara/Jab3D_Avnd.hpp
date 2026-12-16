#pragma once

#include "gesture_process.hpp"

#include <halp/audio.hpp>
#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/jab.h>

#include <optional>

namespace puara_gestures::objects
{

class Jab3D_Avnd : public TimedProcess<Jab3D_Avnd>
{
public:
  halp_meta(name, "Jab 3D")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_jab_3d")
  halp_meta(
      description,
      "Detects jabs on three axes of acceleration data. Output 3D is the range of "
      "each axis, signed by the direction of its jab, while the jab lasts. Jab X, "
      "Jab Y and Jab Z send one value when a jab starts on that axis: its "
      "strength, positive for a swing up and negative for a swing down.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "70cf4250-d66e-4a78-824f-4b51fb3d0075")

  struct
  {
    struct : halp::val_port<"Acceleration 3D", puara_gestures::Coord3D>
    {
      void update(Jab3D_Avnd& self) { self.pending = true; }
    } accel_3D;
    halp::knob_f32<"Threshold", halp::range{0.0, 50.0, 5.0}> jab_threshold;
    halp::spinbox_i32<"Window (samples)", halp::range{2, 200, 10}> window;
    halp::spinbox_i32<"Min interval (ms)", halp::range{0, 10000, 0}> min_interval;
  } inputs;

  struct
  {
    halp::val_port<"Output 3D", puara_gestures::Coord3D> output_3d;
    halp::val_port<"Jab X", std::optional<float>> jab_x;
    halp::val_port<"Jab Y", std::optional<float>> jab_y;
    halp::val_port<"Jab Z", std::optional<float>> jab_z;
  } outputs;

  void run(double time_ms);

  puara_gestures::Jab3D impl;
};

}
