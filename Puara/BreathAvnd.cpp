#include "BreathAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void BreathAvnd::run(double)
{
  outputs.onset.value.reset();
  outputs.end.value.reset();
  outputs.tongue.value.reset();

  impl.attack = inputs.attack.value;
  impl.release = inputs.release.value;
  impl.onThreshold = inputs.on_threshold.value;
  impl.offThreshold = inputs.off_threshold.value;
  impl.articulation = inputs.articulation.value;
  impl.deadzone = inputs.deadzone.value;

  if(!std::exchange(pending, 0u))
    return;

  outputs.level = impl.update(inputs.pressure.value);
  outputs.velocity = impl.velocity;
  outputs.blowing = impl.active;
  outputs.polarity = impl.polarity;
  outputs.onset.value = event(impl.onset, impl.pressure);
  outputs.end.value = event(impl.ended, 1.);
  outputs.tongue.value = event(impl.tongued, impl.velocity);
}

}
