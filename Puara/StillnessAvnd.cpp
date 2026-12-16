#include "StillnessAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void StillnessAvnd::run(double time_ms)
{
  outputs.stop.value.reset();
  outputs.move.value.reset();

  impl.threshold = inputs.threshold.value;
  impl.settleTime = static_cast<unsigned long>(inputs.settle_time.value);

  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.movement.value, static_cast<long>(time_ms));
  outputs.still = impl.still;
  outputs.settled = impl.settled;
  outputs.still_time = impl.stillTime;
  outputs.stop.value = event(impl.onset, 1.);
  outputs.move.value = event(impl.moved, 1.);
}

}
