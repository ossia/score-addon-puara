#include "PointerSphereAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void PointerSphereAvnd::run(double)
{
  impl.radius = inputs.radius.value;
  impl.eye = to_coord(inputs.eye.value);
  impl.fov = inputs.fov.value;

  if(!std::exchange(pending, 0u))
    return;

  outputs.hit = impl.update(inputs.direction.value);
  outputs.point = impl.point;
  outputs.azimuth = impl.azimuth;
  outputs.elevation = impl.elevation;
  outputs.fisheye = impl.fisheye;
  outputs.equirect = impl.equirect;
}

}
