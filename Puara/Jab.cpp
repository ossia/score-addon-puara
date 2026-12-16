#include "Jab.hpp"

#include <utility>

namespace puara_gestures::objects
{

void Jab1D_Avnd::run(double time_ms)
{
  outputs.jab.value.reset();

  impl.threshold = inputs.threshold_param.value;
  impl.minInterval = static_cast<unsigned long>(inputs.min_interval.value);
  if(impl.window() != static_cast<std::size_t>(inputs.window.value))
    impl.window(static_cast<std::size_t>(inputs.window.value));

  if(!std::exchange(pending, false))
    return;

  outputs.output_1d
      = impl.update(inputs.acceleration_1d.value, static_cast<long>(time_ms));
  outputs.jab.value = event(impl.trigger, impl.direction * impl.intensity);
}

}
