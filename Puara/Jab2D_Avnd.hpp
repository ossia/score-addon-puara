#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/jab.h>
#include <puara/structs.h>

#include <optional>

namespace puara_gestures::objects
{

class Jab2D_Avnd : public TimedProcess<Jab2D_Avnd>
{
public:
  halp_meta(name, "Jab 2D")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_jab_2d_avnd")
  halp_meta(
      description,
      "Detects jabs on two axes of acceleration data (X and Y). Output 2D is the "
      "range of each axis, signed by the direction of its jab, while the jab lasts. "
      "Jab X and Jab Y send one value when a jab starts on that axis: its strength, "
      "positive for a swing up and negative for a swing down.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures")
  halp_meta(uuid, "f006bc9b-5148-469f-af35-d3c4360149bd")

  struct
  {
    struct : halp::val_port<"Acceleration 2D", puara_gestures::Coord2D>
    {
      void update(Jab2D_Avnd& self) { self.pending = true; }
    } acceleration_2d;
    halp::knob_f32<"Threshold", halp::range{0.0, 50.0, 5.0}> threshold_param;
    halp::spinbox_i32<"Window (samples)", halp::range{2, 200, 10}> window;
    halp::spinbox_i32<"Min interval (ms)", halp::range{0, 10000, 0}> min_interval;
  } inputs;

  struct
  {
    halp::val_port<"Output 2D", puara_gestures::Coord2D> output_2d;
    halp::val_port<"Jab X", std::optional<float>> jab_x;
    halp::val_port<"Jab Y", std::optional<float>> jab_y;
  } outputs;

  void run(double time_ms);

  puara_gestures::Jab2D impl;
};

}
