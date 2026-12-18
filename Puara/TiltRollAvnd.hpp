#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/simple_tilt_roll.h>

namespace puara_gestures::objects
{

class TiltRollAvnd : public TimedProcess<TiltRollAvnd>
{
public:
  halp_meta(name, "Tilt Roll")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_tilt_roll")
  halp_meta(
      description,
      "Tilt and roll of a device from its accelerometer alone, in radians. It needs "
      "no gyroscope and no magnetometer, and it is right when the device moves "
      "slowly. The Tilt and Roll processes also hold during fast movements, and they "
      "need the three sensors.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "031c5386-90cf-4fe7-98ac-d1f235ecaa6d")

  struct
  {
    struct : halp::val_port<"Acceleration", puara_gestures::Coord3D>
    {
      void update(TiltRollAvnd& self) { self.pending = true; }
    } acceleration;
  } inputs;

  struct
  {
    halp::val_port<"Tilt", float> tilt{0.0f};
    halp::val_port<"Roll", float> roll{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::Tilt_Roll impl;
};

}
