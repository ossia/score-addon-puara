#pragma once

#include <halp/audio.hpp>
#include <halp/value_types.hpp>
#include <puara/structs.h>
#include <puara/utils/chrono.h>

#include <optional>
#include <utility>

namespace puara_gestures::objects
{

//! Value of an event output: `value` when the event happened, nothing otherwise.
inline std::optional<float> event(bool happened, double value)
{
  if(happened)
    return static_cast<float>(value);
  return std::nullopt;
}

//! Reads a button and releases it. Some back-ends leave it pressed after the
//! run, and TouchDesigner calls its update() at every cook.
inline bool pressed(std::optional<halp::impulse_type>& button)
{
  return std::exchange(button, std::nullopt).has_value();
}

inline Coord3D to_coord(const halp::xyz_type<float>& v)
{
  return {v.x, v.y, v.z};
}

//! `v`, or `fallback` when `v` has no length. TouchDesigner has one default
//! value for the three axes, so a direction starts at (0, 0, 0) there.
inline Coord3D direction_or(const halp::xyz_type<float>& v, const Coord3D& fallback)
{
  return (v.x != 0.f || v.y != 0.f || v.z != 0.f) ? to_coord(v) : fallback;
}

/**
 * Base of the gesture processes. `Self` implements `void run(double time_ms)`,
 * where it handles the messages that came since the last run.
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
  // Clears `pending`: score, Pd and Max call update() on every port when they
  // create the object, so the default values would count as messages.
  void prepare([[maybe_unused]] halp::setup info)
  {
#if defined(PUARA_SCORE_CLOCK)
    m_rate = info.rate;
#endif
    pending = 0;
  }

#if defined(PUARA_SCORE_CLOCK)
  using tick = halp::tick_musical;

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

  //! Set by the input ports: a message came since the last run. A process that
  //! reads several ports uses one bit per port.
  unsigned pending{};

protected:
  //! Seconds since the last call, 0 for the first one.
  double step(double time_ms)
  {
    const double dt = m_started ? (time_ms - m_last_ms) / 1000. : 0.;
    m_started = true;
    m_last_ms = time_ms;
    return dt;
  }

private:
  bool m_started{};
  double m_last_ms{};
#if defined(PUARA_SCORE_CLOCK)
  // Jab counts its first min interval from 0 ms. Starting one hour later lets
  // it detect a jab right after the execution starts.
  static constexpr double start_ms = 3600. * 1000.;
  double m_rate{48000.};
#endif
};

}
