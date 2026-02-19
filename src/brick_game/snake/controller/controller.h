#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdbool.h>

#include "../../specification/spec.h"

/**
 * @brief Processes user input and modifies game state
 *
 * This function takes a user action and a key hold flag,
 * then updates the game state accordingly.
 *
 * @param action User action (from enum UserAction_t)
 * @param hold Key hold flag (true - key is held, false - single press)
 */
void userInput(UserAction_t action, bool hold);

/**
 * @brief Updates and returns current game state
 *
 * Calculates the new game state based on current parameters:
 * - Figure positions
 * - Score
 * - Level
 * - Field state
 *
 * @return GameInfo_t structure with current game state
 */
GameInfo_t updateCurrentState();

#endif  // CONTROLLER_H
