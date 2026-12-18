#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/envelope.h>

namespace puara_gestures::objects
{

class EnvelopeAvnd : public TimedProcess<EnvelopeAvnd>
{
public:
  halp_meta(name, "Envelope Follower (control)")
  halp_meta(category, "Analysis/Data")
  halp_meta(c_name, "puara_envelope")
  halp_meta(
      description,
      "Follows the amplitude of a control signal, with separate coefficients for the "
      "attack and the release (0 to 1, applied at each message). Rectify takes the "
      "absolute value of the input first.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "40b1fd9d-a12c-46e3-8c9c-1821588f805a")

  struct
  {
    struct : halp::val_port<"Input", float>
    {
      void update(EnvelopeAvnd& self) { self.pending = true; }
    } input;
    halp::knob_f32<"Attack", halp::range{0.0, 1.0, 0.5}> attack;
    halp::knob_f32<"Release", halp::range{0.0, 1.0, 0.1}> release;
    halp::toggle<"Rectify", halp::default_on_toggle> rectify;
  } inputs;

  struct
  {
    halp::val_port<"Output", float> output{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::Envelope impl;
};

}
