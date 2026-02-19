#ifndef VIEW_H
#define VIEW_H
#include "../brick_game/specification/spec.h"

#define ROW 22
#define COL 12

enum statesForView { GameStart, GameProgress, GamePause, GameEnd };

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes the screen (ncurses)
 */
void init_screen(int argc, char* argv[]);

/**
 * @brief Main game rendering function
 * @param status Current game state (GameInfo_t)
 */
void view(GameInfo_t status);

/**
 * @brief Processes user key presses
 * @return User action (UserAction_t)
 */
enum UserAction_t buttons(void);

void farewellFriend();

#ifdef __cplusplus
}
#endif

#endif  // VIEW_H