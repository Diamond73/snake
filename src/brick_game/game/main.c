#include "main.h"

#include <unistd.h>

int main(int argc, char* argv[]) {
  init_screen(argc, argv);
  srand(time(NULL));

  UserAction_t user = Up;

  while (user != Terminate) {
    user = buttons();
    bool hold = true;
    if (user == Up) hold = false;
    userInput(user, hold);
    GameInfo_t status = updateCurrentState();
    view(status);
  }

  farewellFriend();
  return 0;
}
