#include "Jab3D_Avnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void Jab3D_Avnd::run(double time_ms)
{
  outputs.jab_x.value.reset();
  outputs.jab_y.value.reset();
  outputs.jab_z.value.reset();

  impl.threshold(inputs.jab_threshold.value);
  impl.minInterval(static_cast<unsigned long>(inputs.min_interval.value));
  if(impl.x.window() != static_cast<std::size_t>(inputs.window.value))
    impl.window(static_cast<std::size_t>(inputs.window.value));

  if(!std::exchange(pending, false))
    return;

  impl.update(inputs.accel_3D.value, static_cast<long>(time_ms));
  outputs.output_3d = impl.current_value();
  outputs.jab_x.value = event(impl.x.trigger, impl.x.direction * impl.x.intensity);
  outputs.jab_y.value = event(impl.y.trigger, impl.y.direction * impl.y.intensity);
  outputs.jab_z.value = event(impl.z.trigger, impl.z.direction * impl.z.intensity);
}

}
