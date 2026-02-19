#include "../../game/controller.h"

#include "../model/model.hpp"
void userInput(enum UserAction_t action, bool hold) {
  s21::GameInstance game;
  if (hold && action == Start) {
    t_game_config config;
    game.init(&config);
  }
  if (action == Left && hold) game.left();
  if (action == Right && hold) game.right();
  if (action == Action && hold) game.GoGoFast();
  if (action == Pause && hold) game.pause();
  if (action == Terminate && hold) game.terminate();
}
GameInfo_t updateCurrentState() {
  s21::GameInstance game;
  return game.get_game();
}