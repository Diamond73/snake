#pragma once
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QPainter>
#include <QTextEdit>
#include <QWidget>
#include <iostream>
#include <string>
#include <vector>

#include "../../../specification/spec.h"
#include "../interfaceOfUI.hpp"

namespace s21 {

/**
 * @class QtWindow
 * @brief Qt-based implementation of the game window interface
 *
 * Provides concrete GUI implementation using Qt widgets. Manages the visual
 * representation of the game field, score displays, and user input handling
 * through keyboard events. Supports both Snake and Tetris game visualizations.
 */
class QtWindow : public QWidget, public IWindow {
  Q_OBJECT

 private:
  enum UserAction_t lastKey =
      UserAction_t::Down;                   ///< Last processed user input
  std::vector<std::vector<QLabel*>> tiles;  ///< 2D grid of field cell labels
  std::vector<std::vector<QLabel*>>
      nextTetramino;              ///< Preview grid for Tetris next piece
  QTextEdit* comandsInstruction;  ///< Instructions display area
  QLabel* maxScoreValue;          ///< High score display label
  QLabel* scoreValue;             ///< Current score display label
  QLabel* levelValue;             ///< Current level display label
  QLabel* speedValue;             ///< Current speed display label
  int row;                        ///< Number of rows in game field
  int col;                        ///< Number of columns in game field

 public:
  /**
   * @brief Constructs a new QtWindow instance
   * @param parent Parent widget (default: nullptr)
   */
  explicit QtWindow(QWidget* parent = nullptr);

  /**
   * @brief Update the game field display
   * @param field 2D array representing current game field state
   *
   * Converts integer field codes to colored tiles and updates the display.
   */
  void updateTile(int** field) override;

  /**
   * @brief Initialize the window layout and widgets
   * @param rows Number of rows in game field
   * @param cols Number of columns in game field
   *
   * Creates and arranges all UI components including field tiles,
   * score displays, and instruction panel.
   */
  void init(int rows, int cols) override;

  /**
   * @brief Get the last user action from keyboard input
   * @return enum UserAction_t Most recent key press
   */
  enum UserAction_t getLastUserAction() override;

  /**
   * @brief Update the displayed maximum score
   * @param maxScore Current high score value
   */
  void updateMaxScore(int maxScore) override;

  /**
   * @brief Update the displayed current score
   * @param score Current game score
   */
  void updateScore(int score) override;

  /**
   * @brief Update the displayed game level
   * @param level Current level number
   */
  void updateLevel(int level) override;

  /**
   * @brief Update the displayed game speed
   * @param speed Current speed value/interval
   */
  void updateSpeed(int speed) override;

  /**
   * @brief Update the displayed pause state
   * @param pause Pause status (0 = not paused, 1 = paused)
   *
   * Shows/hides pause indicator on the interface.
   */
  void updatePause(int pause) override;

  /**
   * @brief Update the next tetromino preview (Tetris only)
   * @param next 2D array representing upcoming tetromino shape
   *
   * For Tetris implementation; Snake implementations leave this blank.
   */
  void updateNextTetramino(int** next) override;

 protected:
  /**
   * @brief Handle keyboard press events
   * @param event Qt key event containing pressed key information
   *
   * Converts Qt key codes to UserAction_t enum values and stores
   * the last valid key press.
   */
  void keyPressEvent(QKeyEvent* event) override;
};

}  // namespace s21