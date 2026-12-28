#pragma once

#include <halp/controls.hpp>
#include <halp/messages.hpp>
#include <halp/meta.hpp>
#include <puara/utils/calibration.h>
#include <puara/utils/mahonyQuaternion.h>

#include <optional>
#include <string_view>
#include <vector>

namespace puara_gestures::objects
{

class ImuCalibrationAvnd
{
public:
  halp_meta(name, "IMU Calibration")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_imu_calibration_avnd")
  halp_meta(
      description,
      "Calibrates the accelerometer, the gyroscope, and the magnetometer of any IMU from "
      "one movement, and corrects its readings. Send every raw reading to Reading as a "
      "list of 10 numbers: the seconds since the previous reading, then x, y, and z of "
      "each sensor (0 for a missing sensor). Start begins the calibration, Step tells "
      "what to do, and Confirm says that the instrument is in the requested pose.")
  halp_meta(
      manual_url,
      "https://github.com/Puara/puara-gestures/blob/main/docs/imu-calibration.md")
  halp_meta(uuid, "4155be2c-9f07-4bbd-a5c1-2bf57f13f250")

  struct
  {
    halp::toggle<"Southern hemisphere"> southern;
  } inputs;

  struct
  {
    halp::val_port<"Step", std::string_view> step;
    halp::val_port<"Problem", std::string_view> problem;
    halp::val_port<"Progress", float> progress;
    // One bit per direction, see ImuCalibrationGuide::hasSeen().
    halp::val_port<"Directions", int> directions;
    halp::val_port<"Readings", int> readings;
    halp::val_port<"Accelerometer", halp::xyz_type<float>> accl;
    halp::val_port<"Gyroscope", halp::xyz_type<float>> gyro;
    halp::val_port<"Magnetometer", halp::xyz_type<float>> magn;
    // w, x, y, z
    halp::val_port<"Orientation", std::array<float, 4>> orientation;
    halp::val_port<"Disturbed", bool> disturbed;
    // Error and uncertainty of the accelerometer, of the magnetometer, of the turn
    // between both, and of the gyroscope. Then the inclination, in degrees.
    halp::val_port<"Quality", std::array<float, 9>> quality;
    // The numbers of ImuCalibration::save(), each time they change.
    halp::val_port<"Calibration", std::optional<std::vector<float>>> calibration;
  } outputs;

  // One reading, or several of them in one list.
  void reading(const std::vector<double>& values);
  void start();
  void confirm() { guide.confirm(); }
  // Learns the level pose and the front again, and keeps the rest.
  void mounting() { guide.startMounting(); }
  void cancel();
  // Uses the numbers of an earlier calibration.
  void restore(const std::vector<double>& values);

  halp_start_messages(ImuCalibrationAvnd)
    halp::func_ref<"Reading", &ImuCalibrationAvnd::reading> m_reading;
    halp::func_ref<"Start", &ImuCalibrationAvnd::start> m_start;
    halp::func_ref<"Confirm", &ImuCalibrationAvnd::confirm> m_confirm;
    halp::func_ref<"Mounting", &ImuCalibrationAvnd::mounting> m_mounting;
    halp::func_ref<"Cancel", &ImuCalibrationAvnd::cancel> m_cancel;
    halp::func_ref<"Restore", &ImuCalibrationAvnd::restore> m_restore;
  halp_end_messages

  void operator()();

private:
  void follow(const Imu9Axis& raw, double seconds);

  utils::ImuCalibrationGuide guide;
  MahonyQuaternionFilter filter;
  utils::ImuCalibration::Values sent{};
  int count = 0;
};

}
