#include "EnvelopeAvnd.hpp"

#include <utility>

namespace puara_gestures::objects
{

void EnvelopeAvnd::run(double)
{
  impl.attack = inputs.attack.value;
  impl.release = inputs.release.value;
  impl.rectify = inputs.rectify.value;

  if(!std::exchange(pending, 0u))
    return;

  outputs.output = impl.update(inputs.input.value);
}

}
