#pragma once

#include <chrono>
#include <list>
#include <memory>
#include <optional>

#include "../../specification/spec.h"
#include "Point.h"
#include "game_state.hpp"

namespace s21 {

/**
 * @class ISnake
 * @brief Interface for snake entity
 *
 * Defines the contract for snake implementations, providing access to
 * snake segments and controlling its movement and growth behavior.
 */
class ISnake {
 public:
  virtual ~ISnake() = default;

  /**
   * @brief Get all snake body segments
   * @return const reference to list of points representing snake segments
   */
  virtual const std::list<t_Point> &getSegments() const = 0;

  /**
   * @brief Get snake head position
   * @return Point representing head coordinates
   */
  virtual t_Point getHead() const = 0;

  /**
   * @brief Get snake tail position
   * @return Point representing tail coordinates
   */
  virtual t_Point getTail() const = 0;

  /**
   * @brief Move snake one step in current direction
   */
  virtual void move() = 0;

  /**
   * @brief Grow snake by one segment
   * Called when snake consumes food
   */
  virtual void grov() = 0;

  /**
   * @brief Set snake movement direction
   * @param newDir Desired direction
   */
  virtual void setDir(Direction newDir) = 0;
};

/**
 * @class IField
 * @brief Interface for game field
 *
 * Defines the contract for field implementations, managing the grid
 * of cells that contain walls, food, or are empty.
 */
class IField {
 public:
  virtual ~IField() = default;

  /**
   * @brief Get cell type at specified position
   * @param point Position to query
   * @return CellType at the given position
   */
  virtual CellType getCell(const t_Point &point) const = 0;

  /**
   * @brief Set cell type at specified position
   * @param point Position to modify
   * @param type New cell type
   */
  virtual void setCell(const t_Point &, CellType type) = 0;

  /**
   * @brief Get field width
   * @return Width in cells
   */
  virtual int getWidth() const = 0;

  /**
   * @brief Get field height
   * @return Height in cells
   */
  virtual int getHeight() const = 0;

  /**
   * @brief Get field data for view rendering
   * @return 2D array representation of field
   */
  virtual int **forView() const = 0;

  /**
   * @brief Clear all non-wall cells from field
   */
  virtual void clear() = 0;
};

/**
 * @class IPositionGenerator
 * @brief Interface for position generation strategy
 *
 * Defines the contract for generating valid positions for game elements
 * (food, bonuses, etc.) and managing occupied cells.
 */
class IPositionGenerator {
 public:
  virtual ~IPositionGenerator() = default;

  /**
   * @brief Generate valid position for specified cell type
   * @param type Type of element to place
   * @param prevPoint Previous position (for sequential generation)
   * @return Valid position coordinates
   */
  virtual t_Point generatePosForCell(CellType type, t_Point prevPoint) = 0;

  /**
   * @brief Remove cell from occupied tracking
   * @param cell Position to remove
   */
  virtual void delCell(t_Point cell) = 0;

  /**
   * @brief Add cell to occupied tracking
   * @param cell Position to add
   */
  virtual void addCell(t_Point cell) = 0;

  /**
   * @brief Get number of currently occupied cells
   * @return Count of tracked occupied positions
   */
  virtual int getSize() = 0;
};

/**
 * @class IGameRules
 * @brief Interface for game rules validation
 *
 * Defines the contract for determining game state based on
 * collisions and other game events.
 */
class IGameRules {
 public:
  virtual ~IGameRules() = default;

  /**
   * @brief Judge game state based on cell collision
   * @param type Cell type that snake collided with
   * @param GameDes Current game state
   * @return Updated game state after collision evaluation
   */
  virtual t_GameState Judge(const CellType type, t_GameState GameDes) const = 0;
};

/**
 * @class ITimer
 * @brief Interface for game timing mechanism
 *
 * Defines the contract for managing game ticks and timing events.
 */
class ITimer {
 public:
  virtual ~ITimer() = default;

  /**
   * @brief Set main game interval timer
   * @param time Time value in milliseconds
   */
  virtual void setTime(int time) = 0;

  /**
   * @brief Check if timer is ready for next game tick
   * @return true if ready for update, false otherwise
   */
  virtual bool areYouReadySon() = 0;

  /**
   * @brief Get current main timer value
   * @return Current timer value
   */
  virtual int getTimer() = 0;

  /**
   * @brief Get current secondary timer value
   * @return Current secondary timer value
   */
  virtual int getSecondTimer() = 0;

  /**
   * @brief Set secondary timer value
   * @param time New time value
   */
  virtual void setSecondTimer(int time) = 0;
};

/**
 * @class IRecord
 * @brief Interface for high score management
 *
 * Defines the contract for persisting and retrieving high scores.
 */
class IRecord {
 public:
  virtual ~IRecord() = default;

  /**
   * @brief Write current high score to persistent storage
   */
  virtual void writeHighScore() = 0;

  /**
   * @brief Check if current score is a new high score
   * @param score Current game score to evaluate
   */
  virtual void checkHighScore(int score) = 0;

  /**
   * @brief Get current high score from storage
   * @return Current high score value
   */
  virtual int getHighScore() = 0;
};

}  // namespace s21