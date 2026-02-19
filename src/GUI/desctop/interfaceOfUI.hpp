#pragma once
#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QWidget>

namespace s21 {

/**
 * @class IWindow
 * @brief Interface for the game's graphical user interface window
 *
 * Defines the contract for all GUI implementations, providing methods
 * to initialize the display, update game elements, and retrieve user input.
 * Supports both Snake and Tetris games through common interface methods.
 */
class IWindow {
 public:
  virtual ~IWindow() = default;

  /**
   * @brief Initialize the game window with specified dimensions
   * @param row Number of rows in the game field
   * @param col Number of columns in the game field
   *
   * Sets up the window layout, creates tiles/sprites, and prepares
   * the display for rendering.
   */
  virtual void init(int row, int col) = 0;

  /**
   * @brief Update the game field display
   * @param field 2D array representing current game field state
   *
   * Renders the current state of all cells on the game board.
   */
  virtual void updateTile(int** field) = 0;

  /**
   * @brief Update the displayed maximum score
   * @param maxScore Current high score value
   */
  virtual void updateMaxScore(int maxScore) = 0;

  /**
   * @brief Update the displayed current score
   * @param score Current game score
   */
  virtual void updateScore(int score) = 0;

  /**
   * @brief Update the displayed game level
   * @param level Current level number
   */
  virtual void updateLevel(int level) = 0;

  /**
   * @brief Update the displayed game speed
   * @param speed Current speed value/interval
   */
  virtual void updateSpeed(int speed) = 0;

  /**
   * @brief Update the displayed pause state
   * @param pause Pause status (0 = not paused, 1 = paused)
   */
  virtual void updatePause(int pause) = 0;

  /**
   * @brief Get the last user action from input queue
   * @return enum UserAction_t Last performed user action
   *
   * Retrieves and consumes the most recent user input event.
   */
  virtual enum UserAction_t getLastUserAction() = 0;

  /**
   * @brief Update the next tetromino preview (Tetris only)
   * @param next 2D array representing upcoming tetromino shape
   *
   * For Tetris implementation; Snake implementations may ignore this.
   */
  virtual void updateNextTetramino(int** next) = 0;
};

}  // namespace s21