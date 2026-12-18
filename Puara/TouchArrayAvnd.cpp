#include "TouchArrayAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void TouchArrayAvnd::run(double)
{
  auto& stripes = inputs.touch_array.value;
  if(!std::exchange(pending, 0u) || stripes.size() < 2 * edge_stripes)
    return;

  impl.update(stripes.data(), static_cast<int>(stripes.size()));
  outputs.total_touch = impl.totalTouchAverage;
  outputs.top_touch = impl.topTouchAverage;
  outputs.middle_touch = impl.middleTouchAverage;
  outputs.bottom_touch = impl.bottomTouchAverage;
  outputs.total_brush = impl.totalBrush;
  outputs.total_rub = impl.totalRub;
}

}
