#include "DerivativeAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void DerivativeAvnd::run(double time_ms)
{
  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.input.value, step(time_ms));
  outputs.velocity = impl.velocity;
  outputs.acceleration = impl.acceleration;
  outputs.jerk = impl.jerk;
}

}
