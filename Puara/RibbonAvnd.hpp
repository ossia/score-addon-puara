#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/ribbon.h>

#include <optional>

namespace puara_gestures::objects
{

class RibbonAvnd : public TimedProcess<RibbonAvnd>
{
public:
  halp_meta(name, "Ribbon")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_ribbon")
  halp_meta(
      description,
      "Gestures on a touch strip: the speed and the direction of a slide, touches, "
      "releases and taps. Position is where the finger is and Touched tells whether "
      "it is there. Velocity is in units per second. A touch that is shorter than "
      "Tap time and moves less than Tap travel is a tap.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "6d59bc10-535c-4334-af87-d28bb6237be8")

  struct
  {
    struct : halp::val_port<"Position", float>
    {
      void update(RibbonAvnd& self) { self.pending = true; }
    } position;
    struct : halp::val_port<"Touched", bool>
    {
      void update(RibbonAvnd& self) { self.pending = true; }
    } touched;
    halp::spinbox_i32<"Tap time (ms)", halp::range{0, 10000, 200}> tap_time;
    halp::spinbox_f32<"Tap travel", halp::range{0.0, 100000.0, 0.05}> tap_travel;
  } inputs;

  struct
  {
    halp::val_port<"Last position", float> last_position{0.0f};
    halp::val_port<"Velocity", float> velocity{0.0f};
    halp::val_port<"Direction", int> direction{0};
    halp::val_port<"Active", bool> active{false};
    halp::val_port<"Touch", std::optional<float>> touch;
    halp::val_port<"Release", std::optional<float>> release;
    halp::val_port<"Tap", std::optional<float>> tap;
  } outputs;

  void run(double time_ms);

  puara_gestures::Ribbon impl;
};

}
