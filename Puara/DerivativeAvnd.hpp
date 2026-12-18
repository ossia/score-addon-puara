#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/derivative.h>

namespace puara_gestures::objects
{

class DerivativeAvnd : public TimedProcess<DerivativeAvnd>
{
public:
  halp_meta(name, "Derivative")
  halp_meta(category, "Analysis/Data")
  halp_meta(c_name, "puara_derivative")
  halp_meta(
      description,
      "Velocity, acceleration and jerk of a signal (first, second and third "
      "derivatives), in units per second. score measures the time between two messages "
      "in whole audio buffers, so the velocity of a steady movement fluctuates when "
      "the messages come almost as fast as the buffers. Smooth the output in that "
      "case, or use Rate of change for the slope over a longer window.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "b33bf4f5-50c4-4a67-a930-94e24c04cb37")

  struct
  {
    struct : halp::val_port<"Input", float>
    {
      void update(DerivativeAvnd& self) { self.pending = true; }
    } input;
  } inputs;

  struct
  {
    halp::val_port<"Velocity", float> velocity{0.0f};
    halp::val_port<"Acceleration", float> acceleration{0.0f};
    halp::val_port<"Jerk", float> jerk{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::Derivative impl;
};

}
