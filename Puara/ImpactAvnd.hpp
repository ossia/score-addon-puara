#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/impact.h>

#include <optional>

namespace puara_gestures::objects
{

class ImpactAvnd : public TimedProcess<ImpactAvnd>
{
public:
  halp_meta(name, "Impact")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_impact")
  halp_meta(
      description,
      "Detects hits and drum strokes in a signal that jumps and falls back "
      "(magnitude of an acceleration, piezo, pressure). Strike fires once when the "
      "input reaches Threshold. Intensity keeps the highest value of the last hit. "
      "The next hit needs the input to go below Release threshold first, and Min "
      "interval to be over.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "7f7a6b5a-d4bf-49d1-8e28-2de729eb1ad7")

  struct
  {
    struct : halp::val_port<"Input", float>
    {
      void update(ImpactAvnd& self) { self.pending = true; }
    } input;
    halp::spinbox_f32<"Threshold", halp::range{0.0, 100000.0, 1.0}> threshold;
    halp::spinbox_f32<"Release threshold", halp::range{0.0, 100000.0, 0.5}>
        release_threshold;
    halp::spinbox_i32<"Min interval (ms)", halp::range{0, 10000, 0}> min_interval;
  } inputs;

  struct
  {
    halp::val_port<"Intensity", float> intensity{0.0f};
    halp::val_port<"Count", int> count{0};
    halp::val_port<"Strike", std::optional<float>> strike;
  } outputs;

  void run(double time_ms);

  puara_gestures::Impact impl;
};

}
