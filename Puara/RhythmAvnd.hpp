#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/rhythm.h>

#include <optional>

namespace puara_gestures::objects
{

class RhythmAvnd : public TimedProcess<RhythmAvnd>
{
public:
  halp_meta(name, "Rhythm Tracker")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_rhythm")
  halp_meta(
      description,
      "Tempo and beat position from a series of onsets (taps, steps, jabs). An onset "
      "is an input that reaches Threshold (whole numbers), or any message to Tap, so "
      "that the event output of another gesture can drive it. Interval is the time "
      "between the last two onsets and Figure its length in beats. Smoothing (0 to "
      "1) steadies the tempo. A silence longer than Timeout starts a new tempo.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "e3627610-7e53-445a-82d7-394b6cff09a3")

  struct
  {
    struct : halp::val_port<"Input", int>
    {
      void update(RhythmAvnd& self) { self.pending = true; }
    } input;
    halp::impulse_button<"Tap"> tap;
    halp::spinbox_i32<"Threshold", halp::range{1, 100000, 1}> threshold;
    halp::knob_f32<"Smoothing", halp::range{0.0, 1.0, 0.5}> smoothing;
    halp::spinbox_i32<"Timeout (ms)", halp::range{1, 60000, 3000}> timeout;
    halp::spinbox_i32<"Beats per bar", halp::range{1, 32, 4}> beats_per_bar;
    halp::toggle<"Estimate beats per bar"> estimate;
  } inputs;

  struct
  {
    halp::val_port<"Tempo", float> tempo{0.0f};
    halp::val_port<"Period (ms)", float> period{0.0f};
    halp::val_port<"Interval (ms)", float> interval{0.0f};
    halp::val_port<"Frequency (Hz)", float> frequency{0.0f};
    halp::val_port<"Figure", float> figure{0.0f};
    halp::val_port<"Subdivision", int> subdivision{1};
    halp::val_port<"Beat", int> beat{0};
    halp::val_port<"Bar", int> bar{0};
    halp::val_port<"Beats per bar", int> beats_per_bar{4};
    halp::val_port<"Count", int> count{0};
    halp::val_port<"Onset", std::optional<float>> onset;
  } outputs;

  void run(double time_ms);

  puara_gestures::Rhythm impl;
};

}
