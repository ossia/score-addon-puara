#include "ImuCalibrationAvnd.hpp"

#include <algorithm>

namespace puara_gestures::objects
{
namespace
{
using Step = utils::ImuCalibrationGuide::Step;
using Problem = utils::ImuCalibrationGuide::Problem;

std::string_view label(Step step)
{
  switch(step)
  {
    case Step::turning:
      return "turning";
    case Step::level:
      return "level";
    case Step::front:
      return "front";
    case Step::done:
      return "done";
    default:
      return "idle";
  }
}

std::string_view label(Problem problem)
{
  switch(problem)
  {
    case Problem::tooFast:
      return "too fast";
    case Problem::metal:
      return "metal";
    case Problem::missingDirections:
      return "missing directions";
    case Problem::moving:
      return "moving";
    case Problem::notRaised:
      return "not raised";
    default:
      return "";
  }
}

halp::xyz_type<float> xyz(const Coord3D& v)
{
  return {float(v.x), float(v.y), float(v.z)};
}
}

void ImuCalibrationAvnd::reading(const std::vector<double>& values)
{
  for(std::size_t i = 0; i + 10 <= values.size(); i += 10)
  {
    const double* v = values.data() + i;
    follow({{v[1], v[2], v[3]}, {v[4], v[5], v[6]}, {v[7], v[8], v[9]}}, v[0]);
  }
}

void ImuCalibrationAvnd::follow(const Imu9Axis& raw, double seconds)
{
  ++count;
  if(guide.update(raw, seconds) && guide.step == Step::done)
  {
    filter.reset(); // the axes have changed
  }

  Imu9Axis imu = guide.calibration.apply(raw);
  outputs.accl = xyz(imu.accl);
  outputs.gyro = xyz(imu.gyro);
  outputs.magn = xyz(imu.magn);
  if(!guide.calibration.calibrated)
  {
    return;
  }

  outputs.disturbed = guide.calibration.disturbed(imu.magn, filter.quaternion);
  if(outputs.disturbed)
  {
    imu.magn = {};
  }
  filter.startOrUpdate(imu, seconds);
}

void ImuCalibrationAvnd::start()
{
  guide.calibration.southernHemisphere = inputs.southern;
  count = 0;
  guide.start();
}

void ImuCalibrationAvnd::cancel()
{
  guide.cancel();
  filter.reset();
}

void ImuCalibrationAvnd::restore(const std::vector<double>& values)
{
  utils::ImuCalibration::Values all;
  if(values.size() != all.size())
  {
    return;
  }
  std::copy(values.begin(), values.end(), all.begin());
  if(guide.calibration.restore(all))
  {
    filter.reset();
  }
}

void ImuCalibrationAvnd::operator()()
{
  const auto& c = guide.calibration;
  outputs.step = label(guide.step);
  outputs.problem = label(guide.problem);
  outputs.progress = float(guide.progress());
  outputs.readings = count;
  int directions = 0;
  for(int i = 0; i < 27; ++i)
  {
    directions |= int(guide.hasSeen(i)) << i;
  }
  outputs.directions = directions;

  const Quaternion q = filter.getQuaternion();
  outputs.orientation.value = {float(q.w), float(q.x), float(q.y), float(q.z)};
  outputs.quality.value
      = {float(c.accl.error), float(c.accl.uncertainty), float(c.magn.error),
         float(c.magn.uncertainty), float(c.error), float(c.uncertainty),
         float(c.gyro.error), float(c.gyro.uncertainty), float(c.inclination)};

  outputs.calibration.value.reset();
  if(c.calibrated)
  {
    const auto values = c.save();
    if(values != sent)
    {
      sent = values;
      outputs.calibration.value.emplace(values.begin(), values.end());
    }
  }
}

}
