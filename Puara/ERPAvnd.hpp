#pragma once

#include <halp/audio.hpp>
#include <halp/controls.hpp>
#include <halp/meta.hpp>
#include <xtensor/containers/xarray.hpp>

#include <optional>
#include <vector>

namespace puara_gestures::objects
{

class ERPAvnd
{
public:
  halp_meta(name, "ERP")
  halp_meta(category, "Analysis/Biodata")
  halp_meta(c_name, "puara_erp_avnd")
  halp_meta(
      description,
      "Computes an Event-Related Potential (ERP) from a signal and triggers. Each "
      "Signal message is a list of samples taken at Sample rate. A trigger starts an "
      "epoch of Duration seconds, and the ERP is the average of the epochs so far.")
  halp_meta(manual_url, "https://github.com/dav0dea/goofi-pipe")
  halp_meta(uuid, "4f9c3a03-48df-4c30-ba0e-653989b37843")

  enum class BaselineCorrection
  {
    None,
    Mean
  };

  struct ins
  {
    struct signal_port : halp::val_port<"Signal", std::vector<double>>
    {
      // Without it, score copies the address's last list into the port on
      // every audio buffer, and each copy would be appended as a new chunk.
      static constexpr bool event = true;
      // The process runs on every audio buffer: only a new message is appended.
      void update(ERPAvnd& self) { self.m_new_chunk = true; }
    } signal;
    halp::val_port<"Trigger", std::optional<bool>> trigger;

    // --- Parameters ---
    halp::knob_f32<"Duration (s)", halp::range{0.0, 3.0, 1.0}> duration;
    halp::enum_t<BaselineCorrection, "Baseline"> baseline{BaselineCorrection::Mean};
    halp::impulse_button<"Reset"> reset;
    halp::toggle<"Delay Retrigger"> delay_retrigger{true};

    // After the other controls, so that documents saved before it keep their ports.
    halp::spinbox_f32<"Sample rate (Hz)", halp::range{1.0, 10000.0, 250.0}> sample_rate;
  } inputs;

  struct outs
  {
    halp::val_port<"ERP", std::vector<double>> erp;
  } outputs;

  void operator()();

private:
  void reset_state();

  // --- State Variables ---
  bool m_new_chunk{false};
  bool m_is_collecting{false};
  int m_erp_count{0};
  std::vector<double> m_collected_chunk;
  xt::xarray<double> m_erp_sum;
};

}
