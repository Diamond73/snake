#pragma once
#include <iostream>
#include <memory>
#include <vector>

#include "../Interfaces.hpp"

namespace s21 {

/**
 * @class FieldInp
 * @brief Concrete implementation of IField for 2D game field management
 *
 * Manages a 2D grid of cells using efficient flat array storage with
 * row pointers for 2D access. Provides methods for cell manipulation,
 * field clearing, and view data generation for rendering.
 */
class FieldInp : public IField {
 private:
  std::unique_ptr<CellType[]> data;  ///< Flat 1D array storing all cell data
  std::unique_ptr<CellType *[]>
      row_ptrs;  ///< Array of pointers to row starts for 2D indexing
  int rows;      ///< Number of rows in the field (height)
  int cols;      ///< Number of columns in the field (width)

 public:
  /**
   * @brief Constructs a new FieldInp instance
   * @param r Number of rows (height)
   * @param c Number of columns (width)
   *
   * Initializes field with specified dimensions, allocates memory,
   * and sets up row pointers for 2D access. Initializes all cells to EMPTY.
   */
  explicit FieldInp(int r, int c);

  /**
   * @brief Generate view-compatible representation of field
   * @return int** 2D array representation for rendering subsystem
   *
   * Converts internal CellType enum to integer codes expected by view.
   * Caller is responsible for freeing returned memory.
   */
  int **forView() const override;

  /**
   * @brief Get field height
   * @return int Number of rows
   */
  int getHeight() const override;

  /**
   * @brief Get field width
   * @return int Number of columns
   */
  int getWidth() const override;

  /**
   * @brief Get cell type at specified position
   * @param point Position coordinates
   * @return CellType at the given position
   * @throws std::out_of_range if coordinates are invalid
   */
  CellType getCell(const t_Point &point) const override;

  /**
   * @brief Set cell type at specified position
   * @param point Position coordinates
   * @param type New cell type
   * @throws std::out_of_range if coordinates are invalid
   */
  void setCell(const t_Point &point, CellType type) override;

  /**
   * @brief Clear all non-wall cells from field
   *
   * Resets all cells that are not of type WALL to EMPTY.
   * Preserves wall layout while removing snake, food, and other elements.
   */
  void clear() override;
};

}  // namespace s21