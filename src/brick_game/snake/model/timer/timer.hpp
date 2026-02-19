#pragma once
#include "../Interfaces.hpp"

namespace s21 {

/**
 * @class TimerImpl
 * @brief Concrete implementation of ITimer using steady_clock
 *
 * Provides timing functionality for game updates using high-resolution
 * steady clock. Manages both normal and fast game speed timers.
 * Used to control game tick rate and animation timing.
 */
class TimerImpl : public ITimer {
 private:
  using clock =
      std::chrono::steady_clock;  ///< High-resolution steady clock type
  clock::time_point lastUpdate;   ///< Timestamp of last timer reset/check
  int timer;        ///< Main game timer interval (normal speed) in milliseconds
  int secondTimer;  ///< Secondary timer interval (fast speed) in milliseconds

 public:
  /**
   * @brief Constructs a new TimerImpl instance
   * @param timePeriodSlow Normal game speed interval in milliseconds
   * @param timePeriodFast Fast game speed interval in milliseconds
   *
   * Initializes timer with specified intervals and sets lastUpdate to current
   * time.
   */
  TimerImpl(int timePeriodSlow, int timePeriodFast)
      : lastUpdate(clock::now()),
        timer(timePeriodSlow),
        secondTimer(timePeriodFast) {}

  /**
   * @brief Set main game timer interval
   * @param time New timer interval in milliseconds
   */
  void setTime(int time) override;

  /**
   * @brief Check if timer period has elapsed since last update
   * @return true if enough time has passed for next game tick, false otherwise
   *
   * Also resets the lastUpdate timestamp when returning true.
   */
  bool areYouReadySon() override;

  /**
   * @brief Get current main timer interval
   * @return int Current timer value in milliseconds
   */
  int getTimer() override;

  /**
   * @brief Get current secondary timer interval
   * @return int Current secondary timer value in milliseconds
   */
  int getSecondTimer() override;

  /**
   * @brief Set secondary timer interval
   * @param time New secondary timer interval in milliseconds
   */
  void setSecondTimer(int time) override;
};

}  // namespace s21