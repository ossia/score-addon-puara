#include "RhythmAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void RhythmAvnd::run(double time_ms)
{
  outputs.onset.value.reset();

  impl.threshold = inputs.threshold.value;
  impl.smoothing = inputs.smoothing.value;
  impl.timeout = inputs.timeout.value;
  impl.estimateTimeSignature = inputs.estimate.value;
  if(!impl.estimateTimeSignature)
    impl.timeSignatureNumerator = inputs.beats_per_bar.value;

  const auto now = static_cast<long>(time_ms);
  const bool tap = pressed(inputs.tap.value);
  bool onset = false;

  if(std::exchange(pending, 0u))
  {
    impl.update(inputs.input.value, now);
    onset = impl.onset;
  }
  if(tap)
  {
    // A tap is a press and a release, unless the input already holds a press.
    impl.update(impl.threshold, now);
    onset |= impl.onset;
    if(inputs.input.value < impl.threshold)
      impl.update(impl.threshold - 1, now);
  }

  outputs.tempo = impl.tempo;
  outputs.period = impl.period;
  outputs.interval = impl.interval;
  outputs.frequency = impl.frequency;
  outputs.figure = impl.figure;
  outputs.subdivision = impl.subdivision;
  outputs.beat = static_cast<int>(impl.beat);
  outputs.bar = static_cast<int>(impl.bar);
  outputs.beats_per_bar = impl.timeSignatureNumerator;
  outputs.count = static_cast<int>(impl.onsetCount);
  outputs.onset.value = event(onset, 1.);
}

}
