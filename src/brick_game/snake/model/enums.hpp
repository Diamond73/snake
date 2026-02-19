#pragma once

/**
 * @file enums.hpp
 * @brief Core enumerations for the Snake game
 *
 * Defines all enumeration types used throughout the game system
 * for direction, cell content, and game state management.
 */

/**
 * @enum Direction
 * @brief Represents possible movement directions for the snake
 *
 * Used for controlling snake movement and input handling.
 * Order follows clockwise rotation: UP → RIGHT → DOWN → LEFT
 */
enum class Direction {
  UP,     ///< Move upward (decreasing Y coordinate)
  RIGHT,  ///< Move rightward (increasing X coordinate)
  DOWN,   ///< Move downward (increasing Y coordinate)
  LEFT    ///< Move leftward (decreasing X coordinate)
};

/**
 * @enum CellType
 * @brief Defines possible content types for a game field cell
 *
 * Used for collision detection, rendering, and game logic.
 * Determines how the cell interacts with the snake and game elements.
 */
enum class CellType {
  EMPTY,  ///< Empty cell, can be occupied by snake or food
  SNAKE,  ///< Cell occupied by snake body segment
  WALL,   ///< Impassable barrier, causes game over on collision
  FOOD    ///< Collectible item, causes snake growth and score increase
};

/**
 * @enum game
 * @brief Represents the current operational state of the game
 *
 * Used for game flow control and state machine transitions.
 * Each state defines different behavior and available actions.
 */
enum class game {
  START,  ///< Initial state, game not yet active
  PAUSE,  ///< Game temporarily suspended, no updates occur
  LIVE,   ///< Normal gameplay state, snake moves and collisions processed
  DEAD,   ///< Game over state, snake has collided with obstacle
  GROW    ///< Special state indicating snake growth after eating food
};