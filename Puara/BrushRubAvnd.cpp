#include "BrushRubAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void BrushRubAvnd::run(double)
{
  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.position.value);
  outputs.brush = impl.brush.value;
  outputs.rub = impl.rub.value;
}

}
