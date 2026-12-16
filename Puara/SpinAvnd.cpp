#include "SpinAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void SpinAvnd::run(double time_ms)
{
  impl.revolution = inputs.revolution.value;
  impl.deadzone = inputs.deadzone.value;
  if(pressed(inputs.reset.value))
    impl.reset();

  if(std::exchange(pending, 0u))
    impl.update(inputs.rate.value, step(time_ms));

  outputs.velocity = impl.velocity;
  outputs.angle = impl.angle;
  outputs.revolutions = impl.revolutions;
  outputs.turns = static_cast<int>(impl.turns);
  outputs.direction = impl.direction;
}

}
