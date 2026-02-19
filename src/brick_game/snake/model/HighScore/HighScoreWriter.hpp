#pragma once
#include <fstream>
#include <iostream>
#include <string>

#include "../Interfaces.hpp"

namespace s21 {

/**
 * @class RecordImpl
 * @brief Concrete implementation of IRecord for high score persistence
 *
 * Manages reading, writing, and checking high scores against persistent
 * storage. Handles file I/O operations to save and retrieve the highest
 * achieved score across game sessions.
 */
class RecordImpl : public IRecord {
 private:
  int HighScore;     ///< Current high score value loaded from storage
  std::string name;  ///< Filename or identifier for high score storage

 public:
  /**
   * @brief Constructs a new RecordImpl instance
   *
   * Initializes the record manager and attempts to load existing
   * high score from persistent storage.
   */
  RecordImpl();

  /**
   * @brief Write current high score to persistent storage
   *
   * Saves the HighScore value to file for persistence between game sessions.
   * Overwrites existing record.
   */
  void writeHighScore() override;

  /**
   * @brief Check if current score exceeds stored high score
   * @param score Current game score to evaluate
   *
   * Updates HighScore if score is greater than current high score.
   * Automatically triggers writeHighScore() when new record is achieved.
   */
  void checkHighScore(int score) override;

  /**
   * @brief Get current high score
   * @return int Highest score achieved across all sessions
   */
  int getHighScore() override;
};

}  // namespace s21