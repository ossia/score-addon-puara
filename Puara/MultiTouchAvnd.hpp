#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/multitouch.h>

namespace puara_gestures::objects
{

class MultiTouchAvnd : public TimedProcess<MultiTouchAvnd>
{
public:
  halp_meta(name, "Multitouch")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_multitouch")
  halp_meta(
      description,
      "Pinch, twist and pan from two touch points. Scale, Spread and Rotation "
      "compare the points to a reference, which is their first position. Anchor "
      "takes the current position as the new reference, for example when a new "
      "gesture starts. Angles are in radians.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "b4a199fd-1f1a-41ce-a506-8995fe967412")

  static constexpr unsigned point_1_port = 1;
  static constexpr unsigned point_2_port = 2;

  struct
  {
    struct : halp::val_port<"Point 1", puara_gestures::Coord2D>
    {
      void update(MultiTouchAvnd& self) { self.pending |= point_1_port; }
    } point_1;
    struct : halp::val_port<"Point 2", puara_gestures::Coord2D>
    {
      void update(MultiTouchAvnd& self) { self.pending |= point_2_port; }
    } point_2;
    halp::impulse_button<"Anchor"> anchor;
  } inputs;

  struct
  {
    halp::val_port<"Scale", float> scale{1.0f};
    halp::val_port<"Rotation", float> rotation{0.0f};
    halp::val_port<"Center", puara_gestures::Coord2D> center;
    halp::val_port<"Distance", float> distance{0.0f};
    halp::val_port<"Angle", float> angle{0.0f};
    halp::val_port<"Spread", float> spread{0.0f};
    halp::val_port<"Distance change", float> distance_change{0.0f};
    halp::val_port<"Rotation change", float> rotation_change{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::MultiTouch impl;
  unsigned seen{};
};

}
