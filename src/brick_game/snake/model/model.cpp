#include "model.hpp"
// GameEngine
namespace s21 {
void GameEngine::SetState(game newState) {
  if (state.state == game::PAUSE && newState == game::PAUSE) {
    state.state = game::LIVE;
  } else
    state.state = newState;
}
void GameEngine::update() {
  if (state.state == game::START) {
    const std::list<t_Point> &SnakeSegments = snake->getSegments();
    auto head = SnakeSegments.begin();

    for (size_t i = 0; i < SnakeSegments.size(); i++) {
      field->setCell(*head, CellType::SNAKE);
      ++head;
    }

    t_Point FirstWall = {0, 0};
    for (int i = 0; i < 21 + 12 + 20 + 11; i++) {
      t_Point boarders =
          generator->generatePosForCell(CellType::WALL, FirstWall);
      field->setCell(FirstWall, CellType::WALL);
      FirstWall = boarders;
    }
    for (int i = 1; i < field->getHeight() - 1; i++) {
      for (int j = 1; j < field->getWidth() - 1; j++) {
        if (field->getCell({j, i}) == CellType::EMPTY) {
          generator->addCell({j, i});
        }
      }
    }
    state.score = 4;
  }

  if (state.state == game::LIVE) {
    auto tail = snake->getTail();
    snake->move();
    auto head = snake->getHead();
    auto headCell = field->getCell(head);
    state = rules->Judge(headCell, state);
    if (state.state != game::DEAD) {
      field->setCell(head, CellType::SNAKE);
      field->setCell(tail, CellType::EMPTY);
      generator->addCell(tail);
      generator->delCell(head);
    }
    if (state.state == game::GROW) {
      snake->grov();
      tail = snake->getTail();
      field->setCell(tail, CellType::SNAKE);
      generator->delCell(tail);
      state.level = state.score / 5;
      state.score++;
      record->checkHighScore(state.score);
    }
    if (state.state == game::DEAD) record->writeHighScore();
  }

  if (state.state == game::GROW || state.state == game::START) {
    t_Point lastFoodPos = generator->generatePosForCell(CellType::FOOD, {0, 0});
    field->setCell(lastFoodPos, CellType::FOOD);
    state.state = game::LIVE;
  }
}
int GameEngine::getHighScore() { return record->getHighScore(); }
int GameEngine::getLevel() { return state.level; }
void GameEngine::ChangeDir(Direction dir) { snake->setDir(dir); }

GameInfo_t GameEngine::GetModel(bool ReadyToUpdate) {
  GameInfo_t GameState;
  if (ReadyToUpdate || state.state == game::START) this->update();
  GameState.field = field->forView();
  GameState.high_score = record->getHighScore();
  GameState.level = state.level;
  GameState.next = NULL;
  GameState.score = state.score;

  if (state.state == game::PAUSE)
    GameState.pause = statesForView::GamePause;
  else if (state.state == game::LIVE || state.state == game::START)
    GameState.pause = statesForView::GameProgress;
  else if (state.state == game::DEAD)
    GameState.pause = statesForView::GameEnd;
  return GameState;
}
// GameInstance
void GameInstance::init(const t_game_config *config) {
  if (!isGameReady) {
    isGameReady = true;
    isGamePause = false;
    inst = std::make_unique<GameEngine>(
        std::move(snake_create(config)), std::move(field_create(config)),
        std::move(rule_create()), position_generate_create(), record_create());
    inst->SetState(game::START);
    timer = timer_create(config);
  }
}

void GameInstance::left() { inst->ChangeDir(Direction::LEFT); }
void GameInstance::right() { inst->ChangeDir(Direction::RIGHT); }
void GameInstance::pause() {
  if (isGameReady && !i) {
    inst->SetState(game::PAUSE);
    isGamePause = !isGamePause;
  }
}
void GameInstance::terminate() {
  if (isGameReady && !i) {
    inst->SetState(game::DEAD);
    isGameReady = false;
    i = false;
  }
}
void GameInstance::GoGoFast() {
  if (isGameReady && !i && !isGamePause) {
    int speed = timer->getTimer();
    int secondTimer = timer->getSecondTimer();
    timer->setTime(secondTimer);
    timer->setSecondTimer(speed);
  }
}
GameInfo_t GameInstance::get_game() {
  GameInfo_t state{NULL, NULL, 0, 0, 0, 0, 0};
  if (isGameReady && !i) {
    int oldLevel = inst->getLevel();
    state = inst->GetModel(timer->areYouReadySon());
    if (oldLevel != inst->getLevel()) {
      timer->setTime(timer->getTimer() - inst->getLevel());
      timer->setSecondTimer(timer->getSecondTimer() - inst->getLevel());
    }
    state.speed = timer->getTimer();
    if (state.pause == 3) isGameReady = false;
  }
  return state;
}
std::unique_ptr<ISnake> GameInstance::snake_create(
    const t_game_config *config) {
  return std::make_unique<SnakeImpl>(config->snakeHead);
}
std::unique_ptr<IField> GameInstance::field_create(
    const t_game_config *config) {
  return std::make_unique<FieldInp>(config->h, config->w);
}
std::unique_ptr<IGameRules> GameInstance::rule_create() {
  return std::make_unique<GameRulesImpl>();
}
std::unique_ptr<IPositionGenerator> GameInstance::position_generate_create() {
  return std::make_unique<PositionGeneratorImpl>();
}
std::unique_ptr<ITimer> GameInstance::timer_create(
    const t_game_config *config) {
  return std::make_unique<TimerImpl>(config->timerSlow, config->timerFast);
}
std::unique_ptr<IRecord> GameInstance::record_create() {
  return std::make_unique<RecordImpl>();
}
}  // namespace s21