#include "RibbonAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void RibbonAvnd::run(double time_ms)
{
  outputs.touch.value.reset();
  outputs.release.value.reset();
  outputs.tap.value.reset();

  impl.tapMaxTime = inputs.tap_time.value;
  impl.tapMaxTravel = inputs.tap_travel.value;

  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.position.value, inputs.touched.value, step(time_ms));
  outputs.last_position = impl.position;
  outputs.velocity = impl.velocity;
  outputs.direction = impl.direction;
  outputs.active = impl.touched;
  outputs.touch.value = event(impl.onset, impl.position);
  outputs.release.value = event(impl.release, impl.position);
  outputs.tap.value = event(impl.tap, impl.position);
}

}
