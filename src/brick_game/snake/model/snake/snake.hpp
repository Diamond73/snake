#pragma once

#include <math.h>

#include "../Interfaces.hpp"

namespace s21 {

/**
 * @class SnakeImpl
 * @brief Concrete implementation of ISnake representing the player-controlled
 * snake
 *
 * Manages snake body segments, movement direction, growth mechanics,
 * and provides access to snake state information. Uses doubly-linked list
 * for efficient head/tail operations.
 */
class SnakeImpl : public ISnake {
 private:
  std::list<t_Point>
      body;  ///< Snake body segments stored as list of points (head to tail)
  t_Point tailSeg;    ///< Last segment position (used for growth operations)
  Direction currDir;  ///< Current movement direction
  int x_dir;          ///< X-axis direction component (-1, 0, or 1)
  int y_dir;          ///< Y-axis direction component (-1, 0, or 1)

 public:
  /**
   * @brief Constructs a new SnakeImpl instance
   * @param startPos Initial head position
   * @param startDir Initial movement direction (default: RIGHT)
   * @param Lenght Initial snake length including head (default: 4)
   *
   * Creates snake with specified length extending backward from head position
   * opposite to movement direction.
   */
  explicit SnakeImpl(t_Point startPos, Direction startDir = Direction::RIGHT,
                     int Lenght = 4);

  /**
   * @brief Get all snake body segments
   * @return const reference to list of points representing complete snake
   */
  const std::list<t_Point> &getSegments() const override;

  /**
   * @brief Get snake head position
   * @return Point representing head coordinates
   */
  t_Point getHead() const override;

  /**
   * @brief Get snake tail position
   * @return Point representing tail coordinates
   */
  t_Point getTail() const override;

  /**
   * @brief Move snake one step forward in current direction
   *
   * Adds new head position at front, removes tail segment,
   * updates internal state for potential growth.
   */
  void move() override;

  /**
   * @brief Grow snake by preserving tail segment
   *
   * Prevents tail removal on next move operation,
   * effectively increasing snake length by one.
   */
  void grov() override;

  /**
   * @brief Set new movement direction
   * @param newDir Desired direction
   *
   * Prevents 180-degree reverse movement (can't go back into itself).
   * Updates internal direction components.
   */
  void setDir(Direction newDir) override;
};

}  // namespace s21