#include "Spin3DAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void Spin3DAvnd::run(double time_ms)
{
  impl.set_revolution(inputs.revolution.value);
  impl.set_deadzone(inputs.deadzone.value);
  if(pressed(inputs.reset.value))
    impl.reset();

  if(std::exchange(pending, 0u))
  {
    const auto& [x, y, z] = inputs.rate.value;
    impl.update(x, y, z, step(time_ms));
  }

  const auto per_axis = [this](auto member) -> puara_gestures::Coord3D {
    return {
        static_cast<double>(impl.x.*member), static_cast<double>(impl.y.*member),
        static_cast<double>(impl.z.*member)};
  };
  outputs.velocity = impl.current_value();
  outputs.angle = per_axis(&puara_gestures::Spin::angle);
  outputs.revolutions = per_axis(&puara_gestures::Spin::revolutions);
  outputs.turns = per_axis(&puara_gestures::Spin::turns);
  outputs.direction = per_axis(&puara_gestures::Spin::direction);
  outputs.magnitude = impl.magnitude();
}

}
