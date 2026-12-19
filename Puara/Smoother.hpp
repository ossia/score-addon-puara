#pragma once

#include "halp_utils.hpp"

#include <halp/audio.hpp>
#include <halp/controls.hpp>
#include <halp/meta.hpp>

namespace puara_gestures::objects
{
class Smoother
{
public:
  halp_meta(name, "Smoother")
  halp_meta(category, "Analysis/Data")
  halp_meta(c_name, "Smoother")
  halp_meta(
      description,
      "Smooth signals with an exponential moving average filter. "
      "Mode selects the control that sets the filter: "
      "Alpha (direct smoothing coefficient, 0=frozen, 1=no smoothing), "
      "Tau (time constant in seconds) or "
      "Cutoff (equivalent low-pass frequency in Hz). "
      "Cumulative: infinite-window averaging (α = 1/(n+1)), whatever the mode.")
  halp_meta(author, "Luana Belinsky")
  halp_meta(manual_url, "https://ossia.io/score-docs/")
  halp_meta(uuid, "2a664823-b7d5-41c7-aed2-8afc3d7d0e79")

  enum class Mode
  {
    Alpha,
    Tau,
    Cutoff
  };

  // Display limits
  static constexpr float MAX_TAU = 1000.0f;
  static constexpr float MAX_CUTOFF = 2000.0f;

  struct
  {
    halp::data_port<"Signal", "Input signal to smooth (int or float).", float>
        smooth_signal;

    // Cumulative averaging toggle
    halp::toggle<"Cumulative average", halp::toggle_setup{false}> cumulative;

    // Alpha control - direct smoothing coefficient
    halp::hslider_f32<"Alpha coefficient", halp::range{0.0, 1.0, 0.5}> alpha;

    // Time constant in seconds
    halp::spinbox_f32<"Time window tau (s)", halp::range{0.0, MAX_TAU, 1.0}> tau;

    // Cutoff frequency in Hz
    halp::spinbox_f32<"Cutoff frequency (Hz)", halp::range{0.0, MAX_CUTOFF, 2.0}> cutoff;

    // After the other controls, so that documents saved before it keep their ports.
    halp::enum_t<Mode, "Mode"> mode{Mode::Alpha};
  } inputs;

  struct
  {
    halp::data_port<"Smoothed", "Smoothed output signal (float).", float> out;
  } outputs;

  halp::setup setup;
  void prepare(halp::setup info);

  using tick = halp::tick;
  void operator()(halp::tick t);

private:
  // Parameter conversion functions
  static float time_window_to_alpha(float tau_s, float dt);
  static float cutoff_to_alpha(float fc_hz, float dt);

  // Internal filter state
  float filtered{0.0f};
  bool has_filtered{false};

  // Sample counter for cumulative mode
  uint32_t sample_count{0};

  // Default time step (0.01s = 100Hz)
  static constexpr float DEFAULT_DT = 0.01f;
};
}