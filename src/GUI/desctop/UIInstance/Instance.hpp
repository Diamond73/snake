#pragma once
#include <qcoreapplication.h>

#include <QApplication>
#include <QObject>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "../../../specification/spec.h"

namespace s21 {

class QtWindow;

/**
 * @class QtInstance
 * @brief Singleton Qt application instance manager
 *
 * Manages the Qt application lifecycle, window creation, and event handling.
 * Provides thread-safe access to the GUI subsystem and bridges between
 * the game logic and Qt-based visualization.
 */
class QtInstance : public QObject {
  Q_OBJECT

 private:
  int argc;     ///< Command line argument count for QApplication
  char **argv;  ///< Command line argument vector for QApplication
  std::unique_ptr<QApplication> app;  ///< Qt application instance
  std::unique_ptr<QtWindow> window;   ///< Main game window instance
  bool isShutDown = false;            ///< Shutdown flag for clean termination

  /**
   * @brief Private constructor for singleton pattern
   * @param parent Parent QObject (default: nullptr)
   */
  QtInstance(QObject *parent = nullptr);

 public:
  /**
   * @brief Get singleton instance
   * @return Reference to the single QtInstance object
   */
  static QtInstance &inst();

  /**
   * @brief Destructor - ensures proper cleanup
   */
  ~QtInstance();

  /**
   * @brief Initialize Qt application and main window
   * @param rows Game field height in cells
   * @param cols Game field width in cells
   * @param argc Command line argument count
   * @param argv Command line argument vector
   *
   * Creates QApplication and QtWindow instances, sets up the display.
   */
  void init(int rows, int cols, int argc, char *argv[]);

  /**
   * @brief Get the last user button press
   * @return enum UserAction_t Most recent user input action
   *
   * Polls the Qt window for the last processed user input.
   */
  enum UserAction_t getButtons();

  /**
   * @brief Update all game display information
   * @param state Current game state including score, level, field, etc.
   *
   * Updates the entire GUI with the latest game state information.
   */
  void updateDisplay(GameInfo_t state);

  /**
   * @brief Update only the game field tiles
   * @param field 2D array representing current game field
   *
   * Optimized update for just the playing field area.
   */
  void updateTiles(int **field);

  /**
   * @brief Gracefully shutdown the Qt application
   *
   * Sets shutdown flag and initiates application termination.
   */
  void shutdown();
};

}  // namespace s21