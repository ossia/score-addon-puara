#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/stillness.h>

#include <optional>

namespace puara_gestures::objects
{

class StillnessAvnd : public TimedProcess<StillnessAvnd>
{
public:
  halp_meta(name, "Stillness")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_stillness")
  halp_meta(
      description,
      "Detects that a performer or a device stops moving. The input is an amount of "
      "movement that is 0 at rest, such as a speed, a shake or the magnitude of a "
      "gyroscope. Still is on while the input stays within Threshold, and Settled "
      "after Settle time. Stop fires when the stillness starts and Move when it "
      "ends.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "8931deb8-761d-4c82-a4fe-9672c63eb396")

  struct
  {
    struct : halp::val_port<"Movement", float>
    {
      void update(StillnessAvnd& self) { self.pending = true; }
    } movement;
    halp::spinbox_f32<"Threshold", halp::range{0.0, 100000.0, 0.05}> threshold;
    halp::spinbox_i32<"Settle time (ms)", halp::range{0, 600000, 500}> settle_time;
  } inputs;

  struct
  {
    halp::val_port<"Still", bool> still{false};
    halp::val_port<"Settled", bool> settled{false};
    halp::val_port<"Still time (ms)", float> still_time{0.0f};
    halp::val_port<"Stop", std::optional<float>> stop;
    halp::val_port<"Move", std::optional<float>> move;
  } outputs;

  void run(double time_ms);

  puara_gestures::Stillness impl;
};

}
