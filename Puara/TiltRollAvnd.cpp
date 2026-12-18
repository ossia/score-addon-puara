#include "TiltRollAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void TiltRollAvnd::run(double)
{
  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.acceleration.value);
  outputs.tilt = impl.current_tilt_value();
  outputs.roll = impl.current_roll_value();
}

}
