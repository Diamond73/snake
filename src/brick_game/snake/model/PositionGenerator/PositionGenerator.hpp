#pragma once
#include <chrono>
#include <list>
#include <random>

#include "../Interfaces.hpp"

namespace s21 {

/**
 * @class PositionGeneratorImpl
 * @brief Concrete implementation of IPositionGenerator for random position
 * generation
 *
 * Manages a list of free (empty) cells and provides functionality to randomly
 * select positions for placing game elements such as food. Tracks occupied
 * cells to avoid collisions and ensure valid placement.
 */
class PositionGeneratorImpl : public IPositionGenerator {
  std::list<t_Point>
      freeCell;  ///< List of currently free (empty) cell positions

 public:
  /**
   * @brief Generate a valid random position for specified cell type
   * @param type Type of element to place (typically FOOD)
   * @param prevPoint Previous position (used for sequential generation logic)
   * @return t_Point Valid random position coordinates
   *
   * Selects random position from free cells list. If no free cells available,
   * behavior depends on implementation (may return default or throw).
   */
  t_Point generatePosForCell(CellType type, t_Point prevPoint) override;

  /**
   * @brief Remove a cell from free cells list
   * @param cell Position to mark as occupied and remove
   *
   * Called when a cell becomes occupied (e.g., snake moves there, food placed).
   */
  void delCell(t_Point cell) override;

  /**
   * @brief Add a cell to free cells list
   * @param cell Position to mark as free and add
   *
   * Called when a cell becomes empty (e.g., snake moves away, food consumed).
   */
  void addCell(t_Point cell) override;

  /**
   * @brief Get current number of free cells
   * @return int Count of available empty positions
   */
  int getSize() override;
};

}  // namespace s21