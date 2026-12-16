#pragma once

#include <halp/audio.hpp>
#include <puara/utils/chrono.h>

#include <optional>

namespace puara_gestures::objects
{

//! Value of an event output: `value` when the event happened, nothing otherwise.
inline std::optional<float> event(bool happened, double value)
{
  if(happened)
    return static_cast<float>(value);
  return std::nullopt;
}

/**
 * Base of the processes that measure time between messages. `Self` implements
 * `void run(double time_ms)`.
 *
 * In score (PUARA_SCORE_CLOCK), the time is the audio clock of the execution,
 * so it follows offline rendering and does not depend on how the audio driver
 * spaces its callbacks. The other back-ends use the clock of puara-gestures:
 * the Pd and Max message processors give no position in their tick, and the
 * Python and TouchDesigner ones do not call an operator() that takes a tick.
 */
template <typename Self>
class TimedProcess
{
public:
#if defined(PUARA_SCORE_CLOCK)
  using tick = halp::tick_musical;

  // Clears `pending`: score calls update() on every port when it creates the
  // node, so the default value of the input would count as a first message.
  void prepare(halp::setup info)
  {
    m_rate = info.rate;
    pending = false;
  }

  void operator()(halp::tick_musical t)
  {
    static_cast<Self&>(*this).run(start_ms + 1000. * t.position_in_frames / m_rate);
  }
#else
  void operator()()
  {
    static_cast<Self&>(*this).run(utils::getCurrentTimeMicroseconds() / 1000.);
  }
#endif

  //! Set by the input ports: a message came since the last run.
  bool pending{};

private:
#if defined(PUARA_SCORE_CLOCK)
  // Jab counts its first min interval from 0 ms. Starting one hour later lets
  // it detect a jab right after the execution starts.
  static constexpr double start_ms = 3600. * 1000.;
  double m_rate{48000.};
#endif
};

}
