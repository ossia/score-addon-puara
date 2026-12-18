#include "MultiTouchAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void MultiTouchAvnd::run(double)
{
  const auto received = std::exchange(pending, 0u);
  const bool anchor = pressed(inputs.anchor.value);

  // The first update is the reference, so it needs a real value of both points.
  seen |= received;
  if(seen != (point_1_port | point_2_port) || (!received && !anchor))
    return;

  if(received)
    impl.update(inputs.point_1.value, inputs.point_2.value);
  if(anchor)
    impl.anchor();

  outputs.scale = impl.scale;
  outputs.rotation = impl.rotation;
  outputs.center = impl.center;
  outputs.distance = impl.distance;
  outputs.angle = impl.angle;
  outputs.spread = impl.spread;
  outputs.distance_change = impl.distanceDelta;
  outputs.rotation_change = impl.rotationDelta;
}

}
