#pragma once

#include "gesture_process.hpp"

#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <puara/descriptors/segmenter.h>

#include <optional>

namespace puara_gestures::objects
{

class SegmenterAvnd : public TimedProcess<SegmenterAvnd>
{
public:
  halp_meta(name, "Segmenter")
  halp_meta(category, "Analysis/Gestures")
  halp_meta(c_name, "puara_segmenter")
  halp_meta(
      description,
      "Cuts a signal into phrases: a phrase starts when the input reaches On "
      "threshold and ends when it falls to Off threshold. Min active and Min silent "
      "are the number of messages that confirm the start and the end. Start fires "
      "when a phrase starts. End fires when it ends, with its duration in "
      "milliseconds.")
  halp_meta(manual_url, "https://github.com/Puara/puara-gestures/")
  halp_meta(uuid, "12b9a378-5900-4f64-b9aa-44d5388c7474")

  struct
  {
    struct : halp::val_port<"Input", float>
    {
      void update(SegmenterAvnd& self) { self.pending = true; }
    } input;
    halp::spinbox_f32<"On threshold", halp::range{-100000.0, 100000.0, 0.1}>
        on_threshold;
    halp::spinbox_f32<"Off threshold", halp::range{-100000.0, 100000.0, 0.05}>
        off_threshold;
    halp::spinbox_i32<"Min active", halp::range{1, 10000, 1}> min_active;
    halp::spinbox_i32<"Min silent", halp::range{1, 10000, 1}> min_silent;
  } inputs;

  struct
  {
    halp::val_port<"Active", bool> active{false};
    halp::val_port<"Duration (ms)", float> duration{0.0f};
    halp::val_port<"Samples", int> samples{0};
    halp::val_port<"Count", int> count{0};
    halp::val_port<"Start", std::optional<float>> start;
    halp::val_port<"End", std::optional<float>> end;
  } outputs;

  void run(double time_ms);

  puara_gestures::Segmenter impl;
};

}
