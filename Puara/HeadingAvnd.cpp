#include "HeadingAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void HeadingAvnd::run(double)
{
  impl.declination = inputs.declination.value;

  if(!std::exchange(pending, 0u))
    return;

  outputs.heading = impl.update(inputs.acceleration.value, inputs.magnetometer.value);
  outputs.heading_rad = impl.heading_radians;
  outputs.roll = impl.roll;
  outputs.pitch = impl.pitch;
}

}
