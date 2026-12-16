#include "SegmenterAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void SegmenterAvnd::run(double time_ms)
{
  outputs.start.value.reset();
  outputs.end.value.reset();

  impl.onThreshold = inputs.on_threshold.value;
  impl.offThreshold = inputs.off_threshold.value;
  impl.minActiveSamples = static_cast<unsigned int>(inputs.min_active.value);
  impl.minSilentSamples = static_cast<unsigned int>(inputs.min_silent.value);

  if(!std::exchange(pending, 0u))
    return;

  impl.update(inputs.input.value, static_cast<long>(time_ms));
  outputs.active = impl.active;
  outputs.duration = impl.duration;
  outputs.samples = static_cast<int>(impl.samples);
  outputs.count = static_cast<int>(impl.count);
  outputs.start.value = event(impl.onset, 1.);
  outputs.end.value = event(impl.offset, impl.duration);
}

}
