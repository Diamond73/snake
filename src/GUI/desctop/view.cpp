#include "../view.h"

#include "UIInstance/Instance.hpp"

void init_screen(int argc, char* argv[]) {
  s21::QtInstance& instance = s21::QtInstance::inst();
  instance.init(ROW, COL, argc, argv);
}

/**
 * @brief Main game rendering function
 * @param status Current game state (GameInfo_t)
 */
void view(GameInfo_t status) {
  s21::QtInstance& instance = s21::QtInstance::inst();

  instance.updateDisplay(status);
}

/**
 * @brief Processes user key presses
 * @return User action (UserAction_t)
 */
enum UserAction_t buttons(void) {
  s21::QtInstance& instance = s21::QtInstance::inst();
  return instance.getButtons();
}

void farewellFriend() {
  s21::QtInstance& instance = s21::QtInstance::inst();
  instance.shutdown();
}