#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/freefall.h>

#include <optional>

namespace puara_gestures::objects
{

class FreefallAvnd : public TimedProcess<FreefallAvnd>
{
public:
  halp_meta(name, "Freefall")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_freefall")
  halp_meta(
      description,
      "Detects that a device falls or flies (thrown or let go), from the magnitude "
      "of its acceleration. Threshold is in the unit of the sensor: about 0.3 for g, "
      "about 3 for m/s2. Start fires when the fall starts. Land fires when it ends, "
      "with its duration in milliseconds.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "e342c7b2-20bb-4113-b7ab-bab25f3709d3")

  struct
  {
    struct : halp::val_port<"Acceleration", puara_gestures::Coord3D>
    {
      void update(FreefallAvnd& self) { self.pending = true; }
    } acceleration;
    halp::knob_f32<"Threshold", halp::range{0.0, 20.0, 0.3}> threshold;
  } inputs;

  struct
  {
    halp::val_port<"Falling", bool> falling{false};
    halp::val_port<"Fall time (ms)", float> fall_time{0.0f};
    halp::val_port<"Magnitude", float> magnitude{0.0f};
    halp::val_port<"Start", std::optional<float>> start;
    halp::val_port<"Land", std::optional<float>> land;
  } outputs;

  void run(double time_ms);

  puara_gestures::Freefall impl;
};

}
