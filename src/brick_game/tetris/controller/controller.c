#include "../../game/controller.h"

#include "../model/model.h"
#ifdef __cplusplus
extern "C" {
#endif

void userInput(enum UserAction_t action, bool hold) {
  if (action == Start && hold) init();
  if (action == Left && hold) move_left();
  if (action == Right && hold) move_right();
  if (action == Action && hold) rotate();
  if (action == Pause && hold) pause_game();
  if (action == Terminate && hold) terminate();
  if (action == Down && hold) fall();
}
GameInfo_t updateCurrentState() {
  GameInfo_t status;
  get_model(&status);
  return status;
}
#ifdef __cplusplus
}
#endif