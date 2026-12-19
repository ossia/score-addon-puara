#include "Smoother.hpp"

#include "3rdparty/extras/EMA.h"

#include <cmath>

#include <algorithm>
#include <limits>

namespace puara_gestures::objects
{

// Convert time window to alpha: α = 1 - exp(-dt/τ)
float Smoother::time_window_to_alpha(float tau_s, float dt)
{
  if(dt <= 0.0f)
    return 0.5f;
  if(tau_s <= 0.0f)
    return 1.0f;
  if(tau_s == std::numeric_limits<float>::infinity())
    return 0.0f;

  float exponent = -dt / tau_s;
  return 1.0f - std::exp(exponent);
}

// Convert cutoff to alpha: α = 1 - exp(-2π·fc·dt)
float Smoother::cutoff_to_alpha(float fc_hz, float dt)
{
  if(dt <= 0.0f)
    return 0.0f;
  if(fc_hz <= 0.0f)
    return 0.0f;

  float exponent = -2.0f * float(M_PI) * fc_hz * dt;
  return 1.0f - std::exp(exponent);
}

void Smoother::prepare(halp::setup info)
{
  setup = info;

  filtered = 0.0f;
  has_filtered = false;
  sample_count = 0;
}

void Smoother::operator()(halp::tick t)
{
  // Calculate time step
  float dt = DEFAULT_DT;
  if(setup.rate > 0.0)
  {
    const float maybe_dt = static_cast<float>(t.frames) / static_cast<float>(setup.rate);
    if(maybe_dt > 0.0f && maybe_dt < 0.1f)
      dt = maybe_dt;
  }

  const float input_signal = inputs.smooth_signal;

  if(inputs.cumulative)
  {
    // Cumulative mode: α = 1/(n+1)
    float alpha = ema_alpha(true, -1.0, sample_count, dt);

    if(!has_filtered)
    {
      filtered = input_signal;
      has_filtered = true;
    }
    else
    {
      ema_apply_update(filtered, input_signal, alpha);
    }

    sample_count++;
  }
  else
  {
    float alpha = 0.5f;
    switch(inputs.mode.value)
    {
      case Mode::Alpha:
        alpha = std::clamp(static_cast<float>(inputs.alpha), 0.0f, 1.0f);
        break;
      case Mode::Tau:
        alpha = time_window_to_alpha(inputs.tau, dt);
        break;
      case Mode::Cutoff:
        alpha = cutoff_to_alpha(inputs.cutoff, dt);
        break;
    }

    if(!has_filtered)
    {
      filtered = input_signal;
      has_filtered = true;
    }
    else
    {
      filtered = alpha * input_signal + (1.0f - alpha) * filtered;
    }

    sample_count = 0;
  }

  outputs.out = filtered;
}
} // namespace puara_gestures::objects
