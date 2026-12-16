#include "Jab2D_Avnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void Jab2D_Avnd::run(double time_ms)
{
  outputs.jab_x.value.reset();
  outputs.jab_y.value.reset();

  impl.threshold(inputs.threshold_param.value);
  impl.minInterval(static_cast<unsigned long>(inputs.min_interval.value));
  if(impl.x.window() != static_cast<std::size_t>(inputs.window.value))
    impl.window(static_cast<std::size_t>(inputs.window.value));

  if(!std::exchange(pending, false))
    return;

  impl.update(inputs.acceleration_2d.value, static_cast<long>(time_ms));
  outputs.output_2d = impl.current_value();
  outputs.jab_x.value = event(impl.x.trigger, impl.x.direction * impl.x.intensity);
  outputs.jab_y.value = event(impl.y.trigger, impl.y.direction * impl.y.intensity);
}

}
