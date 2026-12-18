#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/pointer.h>

namespace puara_gestures::objects
{

class PointerPlaneAvnd : public TimedProcess<PointerPlaneAvnd>
{
public:
  halp_meta(name, "Pointer Plane")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_pointer_plane")
  halp_meta(
      description,
      "Where a pointing direction meets a flat rectangle, such as a screen. Connect "
      "the Direction of a Pointer. Center, Right and Up place the rectangle, and Eye "
      "is the position of the user (x to the right, y to the front, z up, one unit "
      "for all). Position goes from -1 to 1 across the rectangle and keeps counting "
      "past the edges. Inside tells whether the point is on it.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "c65719a2-4e36-4df3-b185-f8bf7d3ca949")

  struct
  {
    struct : halp::val_port<"Direction", puara_gestures::Coord3D>
    {
      void update(PointerPlaneAvnd& self) { self.pending = true; }
    } direction;
    struct Center
        : halp::xyz_spinboxes_f32<"Center", halp::range{-10000.0, 10000.0, 0.0}>
    {
      Center() { value = {0.f, 2.f, 0.f}; }
    } center;
    struct Right : halp::xyz_spinboxes_f32<"Right", halp::range{-1.0, 1.0, 0.0}>
    {
      Right() { value = {1.f, 0.f, 0.f}; }
    } right;
    struct Up : halp::xyz_spinboxes_f32<"Up", halp::range{-1.0, 1.0, 0.0}>
    {
      Up() { value = {0.f, 0.f, 1.f}; }
    } up;
    halp::spinbox_f32<"Width", halp::range{0.001, 10000.0, 1.6}> width;
    halp::spinbox_f32<"Height", halp::range{0.001, 10000.0, 0.9}> height;
    halp::xyz_spinboxes_f32<"Eye", halp::range{-10000.0, 10000.0, 0.0}> eye;
  } inputs;

  struct
  {
    halp::val_port<"Hit", bool> hit{false};
    halp::val_port<"Inside", bool> inside{false};
    halp::val_port<"Point", puara_gestures::Coord3D> point{{0., 2., 0.}};
    halp::val_port<"Position", puara_gestures::Coord2D> position;
  } outputs;

  void run(double time_ms);

  puara_gestures::PointerPlane impl;
};

}
