#include "FreefallAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void FreefallAvnd::run(double time_ms)
{
  outputs.start.value.reset();
  outputs.land.value.reset();

  impl.threshold = inputs.threshold.value;

  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.acceleration.value, static_cast<long>(time_ms));
  outputs.falling = impl.freefall;
  outputs.fall_time = impl.fallTime;
  outputs.magnitude = impl.magnitude;
  outputs.start.value = event(impl.onset, 1.);
  outputs.land.value = event(impl.landed, impl.fallTime);
}

}
