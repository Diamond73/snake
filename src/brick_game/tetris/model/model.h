/**
 * @file model.h
 * @brief Defines the model structure and methods for MVC communication in the
 * game
 */

#ifndef MODEL_H
#define MODEL_H

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../specification/spec.h"
#include "back_for_model/back_for_model.h"

/**
 * @brief Main game state structure containing all model data
 *
 * This structure holds the complete game state including:
 * - Current and next tetromino pieces
 * - Game field matrix
 * - Score and level information
 * - Timing and pause states
 */
typedef struct game {
  brick_t now;         ///< Currently active falling brick
  brick_t next;        ///< Next brick that will appear
  field_t game_field;  ///< 2D game field matrix
  int score;           ///< Current player score
  int high_score;      ///< All-time high score
  int level;           ///< Current game level (affects speed)
  int speed;           ///< Current falling speed (ms per frame)
  int pause;           ///< Pause state (0 = Start 1 = Work 2 = Pause 3 = End)
  clock_t time;        ///< Timer for movement calculations
} game_t;

/**
 * @defgroup GameLifecycle Game Initialization and Termination
 * @brief Functions for starting and ending the game session
 * @{
 */

/**
 * @brief Initializes the game state
 *
 * Sets up:
 * - Empty game field
 * - Initial brick positions
 * - Default scores and level
 * - Random number generation
 */
void init();

/**
 * @brief Cleans up game resources
 *
 * Performs:
 * - Memory deallocation
 * - High score saving
 * - State reset
 */
void terminate();

/** @} */

/**
 * @defgroup PlayerActions Player Control Functions
 * @brief Gameplay actions triggered by user input
 * @{
 */

/**
 * @brief Moves current brick right if possible
 * @return 1 if movement succeeded, 0 if blocked
 */
int move_right();

/**
 * @brief Moves current brick left if possible
 * @return 1 if movement succeeded, 0 if blocked
 */
int move_left();

/**
 * @brief Rotates current brick clockwise
 * @return 1 if rotation succeeded, 0 if blocked
 */
int rotate();

/**
 * @brief Toggles pause state
 *
 * Switches between:
 * - 1 = Game paused
 * - 0 = Game running
 */
void pause_game();

/**
 * @brief Immediately drops the brick down (hard drop)
 */
void fall();

/** @} */

/**
 * @defgroup StateAccess Game State Accessors
 * @brief Functions to retrieve game state information
 * @{
 */

/**
 * @brief Gets complete game state for rendering
 * @param[out] model Pointer to GameInfo_t structure to populate
 */
void get_model(GameInfo_t *model);

/**
 * @brief Gets direct access to game state structure
 * @return Pointer to the internal game_t structure
 *
 * @warning Use with caution as modifications affect core game logic
 */
game_t *get_status(int pause);

/** @} */

/**
 * @brief Saves high score to persistent storage
 * @param high_score The score value to save
 */
void save_high_score(int high_score);

#endif  // MODEL_H