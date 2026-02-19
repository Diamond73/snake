#ifndef MAIN_H
#define MAIN_H
#include <stdbool.h>
/**
 * @file main.h
 * @brief Main header file combining all game components
 *
 * Contains includes for all core modules:
 * - Rendering (view)
 * - Game logic (model)
 * - Input handling (controller)
 * - ncurses library for terminal output
 */

#include <ncurses.h>  ///< Terminal interface library
#include <stdlib.h>
#include <time.h>

#include "../../GUI/view.h"  ///< Game rendering module
#include "controller.h"
#endif  // MAIN_H
