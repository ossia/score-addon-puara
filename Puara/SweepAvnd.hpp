#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/sweep.h>

#include <optional>

namespace puara_gestures::objects
{

class SweepAvnd : public TimedProcess<SweepAvnd>
{
public:
  halp_meta(name, "Sweep")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_sweep_avnd")
  halp_meta(
      description,
      "Detects large changes of a continuous signal (tilt, position, pressure, fader). "
      "Sweep sends one value when the input rises or falls by more than Threshold "
      "within Window: the size of the change, positive for a rise and negative for a "
      "fall. Output is the size of the sweep while it lasts, with the same sign. Jab "
      "looks for a short swing on an acceleration axis.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "d9904404-d706-420a-9013-9fa618746922")

  enum class Watch
  {
    Both,
    Up,
    Down
  };

  struct
  {
    struct : halp::val_port<"Input", float>
    {
      void update(SweepAvnd& self) { self.pending = true; }
    } input;
    halp::spinbox_f32<"Threshold", halp::range{0.0, 100000.0, 1.0}> threshold;
    halp::spinbox_i32<"Window (ms)", halp::range{1, 60000, 500}> window;
    halp::spinbox_i32<"Smoothing (ms)", halp::range{0, 10000, 0}> smoothing;
    halp::spinbox_i32<"Min interval (ms)", halp::range{0, 60000, 0}> min_interval;
    halp::enum_t<Watch, "Direction"> watch{Watch::Both};
  } inputs;

  struct
  {
    halp::val_port<"Output", float> output{0.0f};
    halp::val_port<"Sweep", std::optional<float>> sweep;
  } outputs;

  void run(double time_ms);

  puara_gestures::Sweep impl;
};

}
