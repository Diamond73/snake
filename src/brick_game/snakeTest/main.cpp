#include "main.h"

#include <gtest/gtest.h>

#include <stdexcept>

#include "game/controller.h"
#include "snake/model/model.hpp"

TEST(SnakeTest, TestOfInit) {
  s21::GameInstance game;
  t_game_config config;
  game.init(&config);
  GameInfo_t state = game.get_game();

  int sizeSnake = 0;
  int sizeEmpty = 0;
  int sizeWals = 0;
  for (int i = 0; i < config.h; i++) {
    for (int j = 0; j < config.w; j++) {
      if (state.field[i][j] == 0)
        sizeEmpty++;
      else if (state.field[i][j] == 1)
        sizeSnake++;
      else if (state.field[i][j] == 2)
        sizeWals++;
    }
  }

  EXPECT_EQ(sizeSnake, 4);
  EXPECT_EQ(sizeEmpty, 195);
  EXPECT_EQ(sizeWals, 64);
  EXPECT_EQ(state.high_score, 0);
  EXPECT_EQ(state.level, 0);
  EXPECT_EQ(state.next, nullptr);
  EXPECT_EQ(state.pause, 1);
  EXPECT_EQ(state.score, 4);
  EXPECT_EQ(state.speed, 500);
  game.terminate();
}

TEST(SnakeTest, TestOfEnd) {
  s21::GameInstance game;
  t_game_config config;
  config.timerSlow = 0;
  game.init(&config);
  GameInfo_t state;
  for (int i = 0; i < 100; i++) state = game.get_game();
  EXPECT_EQ(state.pause, 0);
}

TEST(SnakeTest, TestOfPause) {
  s21::GameInstance game;
  t_game_config config;
  game.init(&config);
  GameInfo_t state;
  game.pause();
  state = game.get_game();
  EXPECT_EQ(state.pause, 2);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
