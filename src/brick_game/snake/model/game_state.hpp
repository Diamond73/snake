#pragma once
#include "enums.hpp"

/**
 * @struct GameState
 * @brief Represents the complete state of the game at any given moment
 *
 * This structure holds all dynamic game parameters including game status,
 * scoring, level progression, and speed settings. Used for state management
 * and view synchronization.
 */
typedef struct GameState {
  game state =
      game::DEAD;      ///< Current game state (active, paused, game over, etc.)
  int score = 0;       ///< Current player score
  int level = 0;       ///< Current game level, affects difficulty and speed
  int speed = 1;       ///< Current game speed multiplier/interval
  int high_score = 0;  ///< Highest score achieved across all sessions
  bool isScoreChange =
      false;  ///< Flag indicating if score was updated this frame

} t_GameState;