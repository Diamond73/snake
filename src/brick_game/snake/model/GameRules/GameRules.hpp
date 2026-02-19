#pragma once
#include "../Interfaces.hpp"

namespace s21 {

/**
 * @class GameRulesImpl
 * @brief Concrete implementation of IGameRules for collision judgment
 *
 * Defines the game rules for determining state changes based on
 * collisions between snake and different cell types. Implements
 * the core game logic for win/lose conditions and scoring events.
 */
class GameRulesImpl : public IGameRules {
 public:
  /**
   * @brief Judge game state based on cell collision type
   * @param type Cell type that snake head collided with
   * @param GameDes Current game state before collision
   * @return t_GameState Updated game state after applying rules
   *
   * Rules:
   * - WALL or SNAKE collision → DEAD state (game over)
   * - FOOD collision → GROW state (increase score and length)
   * - EMPTY collision → maintains current state
   * - Other cases → returns current state unchanged
   */
  t_GameState Judge(const CellType type, t_GameState GameDes) const override;
};

}  // namespace s21