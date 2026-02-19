#pragma once
#include "../GUI/view.h"
#include "Interfaces.hpp"
#include "Point.h"

/**
 * @struct game_config
 * @brief Game configuration parameters and initialization settings
 *
 * This structure contains all configurable parameters for the game,
 * including dimensions, snake starting position, and timing settings.
 * Used for consistent game initialization and runtime configuration.
 */
typedef struct game_config {
  t_Point snakeHead = {4, 10};  ///< Initial snake head position at game start
  int h = ROW;                  ///< Game field height in cells (from view.h)
  int w = COL;                  ///< Game field width in cells (from view.h)
  int timerSlow = 500;  ///< Normal game speed timer interval (milliseconds)
  int timerFast = 125;  ///< Fast game speed timer interval (milliseconds) for
                        ///< accelerated mode

} t_game_config;