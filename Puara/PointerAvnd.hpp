#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/pointer.h>

namespace puara_gestures::objects
{

class PointerAvnd : public TimedProcess<PointerAvnd>
{
public:
  halp_meta(name, "Pointer")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_pointer")
  halp_meta(
      description,
      "Where a handheld device points, from its orientation: a quaternion (w, x, y, "
      "z), or the angles alpha, beta and gamma of a phone browser in degrees. "
      "Azimuth is clockwise from the front and Elevation is above the horizon, both "
      "in degrees. Center declares that the device points at Center azimuth. While "
      "Align is held, the output freezes. Point the device at the frozen cursor, "
      "then release. Align to does the same at once for a known direction. "
      "Calibration stores the result: send it back to the input of the same name to "
      "restore it.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "6a7b5541-df9e-476d-97fd-2da33af79e13")

  static constexpr unsigned orientation_port = 1;
  static constexpr unsigned angles_port = 2;
  static constexpr unsigned align_to_port = 4;
  static constexpr unsigned calibration_port = 8;

  struct
  {
    struct : halp::val_port<"Orientation", puara_gestures::Quaternion>
    {
      void update(PointerAvnd& self) { self.pending |= orientation_port; }
    } orientation;
    struct : halp::val_port<"Angles", puara_gestures::Coord3D>
    {
      void update(PointerAvnd& self) { self.pending |= angles_port; }
    } angles;
    struct Axis : halp::xyz_spinboxes_f32<"Axis", halp::range{-1.0, 1.0, 0.0}>
    {
      Axis() { value = {0.f, 1.f, 0.f}; }
    } axis;
    halp::knob_f32<"Smoothing (s)", halp::range{0.0, 5.0, 0.0}> smoothing;
    halp::impulse_button<"Center"> center;
    halp::spinbox_f32<"Center azimuth", halp::range{-180.0, 180.0, 0.0}> center_azimuth;
    halp::maintained_button<"Align"> align;
    struct : halp::val_port<"Align to", puara_gestures::Coord3D>
    {
      void update(PointerAvnd& self) { self.pending |= align_to_port; }
    } align_to;
    halp::impulse_button<"Reset"> reset;
    struct : halp::val_port<"Calibration", puara_gestures::Quaternion>
    {
      void update(PointerAvnd& self) { self.pending |= calibration_port; }
    } calibration;
    halp::spinbox_f32<"Align fade start", halp::range{0.0, 90.0, 60.0}> fade_start;
    halp::spinbox_f32<"Align fade end", halp::range{0.0, 90.0, 80.0}> fade_end;
  } inputs;

  struct
  {
    halp::val_port<"Direction", puara_gestures::Coord3D> direction{{0., 1., 0.}};
    halp::val_port<"Azimuth", float> azimuth{0.0f};
    halp::val_port<"Elevation", float> elevation{0.0f};
    halp::val_port<"Raw direction", puara_gestures::Coord3D> raw_direction{{0., 1., 0.}};
    halp::val_port<"Aligning", bool> aligning{false};
    halp::val_port<"Calibration", puara_gestures::Quaternion> calibration;
  } outputs;

  void run(double time_ms);

  puara_gestures::Pointer impl;
};

}
