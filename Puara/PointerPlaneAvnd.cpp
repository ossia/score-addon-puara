#include "PointerPlaneAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void PointerPlaneAvnd::run(double)
{
  impl.center = to_coord(inputs.center.value);
  impl.right = direction_or(inputs.right.value, {1., 0., 0.});
  impl.up = direction_or(inputs.up.value, {0., 0., 1.});
  impl.width = inputs.width.value;
  impl.height = inputs.height.value;
  impl.eye = to_coord(inputs.eye.value);

  if(!std::exchange(pending, 0u))
    return;

  outputs.hit = impl.update(inputs.direction.value);
  outputs.inside = impl.inside;
  outputs.point = impl.point;
  outputs.position = impl.position;
}

}
