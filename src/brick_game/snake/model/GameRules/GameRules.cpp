#include "GameRules.hpp"

namespace s21 {

t_GameState GameRulesImpl::Judge(const CellType type,
                                 t_GameState GameDes) const {
  if (type == CellType::WALL || type == CellType::SNAKE || GameDes.score == 200)
    GameDes.state = game::DEAD;
  if (type == CellType::FOOD) GameDes.state = game::GROW;
  return GameDes;
}

}  // namespace s21