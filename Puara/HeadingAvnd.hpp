#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/heading.h>

namespace puara_gestures::objects
{

class HeadingAvnd : public TimedProcess<HeadingAvnd>
{
public:
  halp_meta(name, "Heading")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_heading")
  halp_meta(
      description,
      "Compass heading of a device, corrected for its tilt, from an accelerometer "
      "and a calibrated magnetometer. Heading goes from 0 to 360 degrees. "
      "Declination (degrees) turns the magnetic north into the true north. Roll and "
      "Pitch are in radians.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "f085b258-7370-47c6-b568-26c5db44d390")

  struct
  {
    struct : halp::val_port<"Acceleration", puara_gestures::Coord3D>
    {
      void update(HeadingAvnd& self) { self.pending = true; }
    } acceleration;
    struct : halp::val_port<"Magnetometer", puara_gestures::Coord3D>
    {
      void update(HeadingAvnd& self) { self.pending = true; }
    } magnetometer;
    halp::spinbox_f32<"Declination", halp::range{-180.0, 180.0, 0.0}> declination;
  } inputs;

  struct
  {
    halp::val_port<"Heading", float> heading{0.0f};
    halp::val_port<"Heading (rad)", float> heading_rad{0.0f};
    halp::val_port<"Roll", float> roll{0.0f};
    halp::val_port<"Pitch", float> pitch{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::Heading impl;
};

}
