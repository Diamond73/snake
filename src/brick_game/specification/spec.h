#ifndef SPEC_H
#define SPEC_H

/**
 * @brief Structure containing current game state
 *
 * Contains the game field, next figure, score, level and other parameters
 */
typedef struct GameInfo_t {
  int **field;     ///< 2D array representing the game field
  int **next;      ///< 2D array representing the next figure
  int score;       ///< Current player score
  int high_score;  ///< High score record
  int level;       ///< Current game level
  int speed;       ///< Current game speed (in ms)
  int pause;       ///< Pause flag (1 - game paused, 0 - game active)
} GameInfo_t;

/**
 * @brief Enumeration of possible user actions
 *
 * Used for keyboard input processing
 */
typedef enum UserAction_t {
  Start,      ///< Start game (title screen)
  Pause,      ///< Pause/unpause game
  Terminate,  ///< Terminate game
  Left,       ///< Move left
  Right,      ///< Move right
  Up,         ///< Rotate figure
  Down,       ///< Speed up falling
  Action      ///< Instant drop (Hard drop)
} UserAction_t;

#endif  // SPEC_H