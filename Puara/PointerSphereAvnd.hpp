#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/pointer.h>

namespace puara_gestures::objects
{

class PointerSphereAvnd : public TimedProcess<PointerSphereAvnd>
{
public:
  halp_meta(name, "Pointer Sphere")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_pointer_sphere")
  halp_meta(
      description,
      "Where a pointing direction meets a sphere, such as a dome. Connect the "
      "Direction of a Pointer. Eye is the position of the user from the centre of "
      "the sphere, in the unit of Radius (x to the right, y to the front, z up). "
      "Azimuth and Elevation give the point seen from the centre, in degrees. "
      "Fisheye is the point on a domemaster image of Aperture degrees, and Equirect "
      "the point on an equirectangular image, both from -1 to 1.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "f84455c0-f00f-4d5f-9119-19048f4568ce")

  struct
  {
    struct : halp::val_port<"Direction", puara_gestures::Coord3D>
    {
      void update(PointerSphereAvnd& self) { self.pending = true; }
    } direction;
    halp::spinbox_f32<"Radius", halp::range{0.001, 10000.0, 1.0}> radius;
    halp::xyz_spinboxes_f32<"Eye", halp::range{-10000.0, 10000.0, 0.0}> eye;
    halp::spinbox_f32<"Aperture", halp::range{1.0, 360.0, 180.0}> fov;
  } inputs;

  struct
  {
    halp::val_port<"Hit", bool> hit{false};
    halp::val_port<"Point", puara_gestures::Coord3D> point{{0., 1., 0.}};
    halp::val_port<"Azimuth", float> azimuth{0.0f};
    halp::val_port<"Elevation", float> elevation{0.0f};
    halp::val_port<"Fisheye", puara_gestures::Coord2D> fisheye{{0., -1.}};
    halp::val_port<"Equirect", puara_gestures::Coord2D> equirect;
  } outputs;

  void run(double time_ms);

  puara_gestures::PointerSphere impl;
};

}
