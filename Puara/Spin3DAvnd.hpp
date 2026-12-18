#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/spin.h>

namespace puara_gestures::objects
{

class Spin3DAvnd : public TimedProcess<Spin3DAvnd>
{
public:
  halp_meta(name, "Spin 3D")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_spin_3d")
  halp_meta(
      description,
      "Counts the turns of a device around its three axes, from the rates of a "
      "gyroscope. The outputs are those of Spin, with one value per axis. Magnitude "
      "is the speed of the rotation around any axis.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "2188dadb-a25d-420d-9a2c-51bf3ac85c2d")

  struct
  {
    struct : halp::val_port<"Rate", puara_gestures::Coord3D>
    {
      void update(Spin3DAvnd& self) { self.pending = true; }
    } rate;
    halp::spinbox_f32<"Revolution", halp::range{0.001, 100000.0, 360.0}> revolution;
    halp::spinbox_f32<"Deadzone", halp::range{0.0, 100000.0, 0.0}> deadzone;
    halp::impulse_button<"Reset"> reset;
  } inputs;

  struct
  {
    halp::val_port<"Velocity", puara_gestures::Coord3D> velocity;
    halp::val_port<"Angle", puara_gestures::Coord3D> angle;
    halp::val_port<"Revolutions", puara_gestures::Coord3D> revolutions;
    halp::val_port<"Turns", puara_gestures::Coord3D> turns;
    halp::val_port<"Direction", puara_gestures::Coord3D> direction;
    halp::val_port<"Magnitude", float> magnitude{0.0f};
  } outputs;

  void run(double time_ms);

  puara_gestures::Spin3D impl;
};

}
