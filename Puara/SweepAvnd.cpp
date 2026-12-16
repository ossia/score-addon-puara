#include "SweepAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void SweepAvnd::run(double time_ms)
{
  outputs.sweep.value.reset();

  impl.threshold = inputs.threshold.value;
  impl.windowMs = static_cast<unsigned long>(inputs.window.value);
  impl.smoothMs = static_cast<unsigned long>(inputs.smoothing.value);
  impl.minInterval = static_cast<unsigned long>(inputs.min_interval.value);
  switch(inputs.watch.value)
  {
    case Watch::Both:
      impl.watch = puara_gestures::Sweep::Both;
      break;
    case Watch::Up:
      impl.watch = puara_gestures::Sweep::Up;
      break;
    case Watch::Down:
      impl.watch = puara_gestures::Sweep::Down;
      break;
  }

  if(!std::exchange(pending, false))
    return;

  outputs.output = impl.update(inputs.input.value, static_cast<long>(time_ms));
  outputs.sweep.value = event(impl.trigger, impl.direction * impl.intensity);
}

}
