#include "PointerAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void PointerAvnd::run(double time_ms)
{
  impl.axis = direction_or(inputs.axis.value, {0., 1., 0.});
  impl.smoothing = inputs.smoothing.value;
  impl.alignFadeStart = inputs.fade_start.value;
  impl.alignFadeEnd = inputs.fade_end.value;

  const auto received = std::exchange(pending, 0u);

  if(received & calibration_port)
    impl.setCalibration(inputs.calibration.value);

  if(received & orientation_port)
  {
    impl.update(inputs.orientation.value, step(time_ms));
  }
  else if(received & angles_port)
  {
    const auto& [alpha, beta, gamma] = inputs.angles.value;
    impl.updateW3C(alpha, beta, gamma, step(time_ms));
  }

  if(pressed(inputs.reset.value))
    impl.resetCalibration();
  if(pressed(inputs.center.value))
    impl.center(inputs.center_azimuth.value);
  const auto& target = inputs.align_to.value;
  if((received & align_to_port) && puara_gestures::pointer_math::norm(target) > 0.)
    impl.alignTo(target);

  if(inputs.align.value && !impl.aligning)
    impl.beginAlign();
  else if(!inputs.align.value && impl.aligning)
    impl.endAlign();

  outputs.direction = impl.direction;
  outputs.azimuth = impl.azimuth;
  outputs.elevation = impl.elevation;
  outputs.raw_direction = impl.rawDirection;
  outputs.aligning = impl.aligning;
  outputs.calibration = impl.calibration();
}

}
