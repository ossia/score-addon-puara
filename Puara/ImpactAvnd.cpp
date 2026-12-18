#include "ImpactAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void ImpactAvnd::run(double time_ms)
{
  outputs.strike.value.reset();

  impl.threshold = inputs.threshold.value;
  impl.releaseThreshold = inputs.release_threshold.value;
  impl.minInterval = static_cast<unsigned long>(inputs.min_interval.value);

  if(!std::exchange(pending, 0u))
    return;

  outputs.intensity = impl.update(inputs.input.value, static_cast<long>(time_ms));
  outputs.count = static_cast<int>(impl.count);
  outputs.strike.value = event(impl.strike, impl.intensity);
}

}
