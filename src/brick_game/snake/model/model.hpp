#pragma once

#include <chrono>

#include "../../specification/spec.h"
#include "GameRules/GameRules.hpp"
#include "HighScore/HighScoreWriter.hpp"
#include "Interfaces.hpp"
#include "PositionGenerator/PositionGenerator.hpp"
#include "field/field.hpp"
#include "game_config.hpp"
#include "snake/snake.hpp"
#include "timer/timer.hpp"

namespace s21 {

/**
 * @class GameEngine
 * @brief Core game engine that manages the main game logic and state
 *
 * This class coordinates all game components including snake movement,
 * field management, rule validation, position generation, and high score
 * tracking. It serves as the central controller for the game's business logic.
 */
class GameEngine {
 private:
  bool initVar = false;  ///< Initialization flag for engine components
  std::unique_ptr<ISnake> snake = nullptr;      ///< Snake entity interface
  std::unique_ptr<IField> field = nullptr;      ///< Game field interface
  std::unique_ptr<IGameRules> rules = nullptr;  ///< Game rules validator
  std::unique_ptr<IPositionGenerator> generator =
      nullptr;  ///< Position generator for food/items
  std::unique_ptr<IRecord> record = nullptr;  ///< High score record manager
  t_GameState state;                          ///< Current game state
  t_Point lastFoodPos;                        ///< Last generated food position

 public:
  /**
   * @brief Constructs a new GameEngine instance
   * @param snake_ Unique pointer to snake implementation
   * @param field_ Unique pointer to field implementation
   * @param rules_ Unique pointer to game rules implementation
   * @param pos_gen_ Unique pointer to position generator implementation
   * @param record_ Unique pointer to high score record implementation
   */
  GameEngine(std::unique_ptr<ISnake> snake_, std::unique_ptr<IField> field_,
             std::unique_ptr<IGameRules> rules_,
             std::unique_ptr<IPositionGenerator> pos_gen_,
             std::unique_ptr<IRecord> record_)
      : snake(std::move(snake_)),
        field(std::move(field_)),
        rules(std::move(rules_)),
        generator(std::move(pos_gen_)),
        record(std::move(record_)) {}

  /**
   * @brief Updates the game state for the current frame
   * Handles snake movement, collision detection, and game rules validation
   */
  void update();

  /**
   * @brief Changes the snake's movement direction
   * @param dir New direction for the snake
   */
  void ChangeDir(Direction dir);

  /**
   * @brief Retrieves the current game model state
   * @param ReadyToUpdate Flag indicating if model is ready for update
   * @return GameInfo_t Current game information structure
   */
  GameInfo_t GetModel(bool ReadyToUpdate);

  /**
   * @brief Sets the current game state
   * @param gameState New state to set
   */
  void SetState(game stateState);

  /**
   * @brief Gets the current high score
   * @return int Current high score value
   */
  int getHighScore();

  /**
   * @brief Gets the current game level
   * @return int Current level number
   */
  int getLevel();
};

/**
 * @class GameInstance
 * @brief Singleton-like game instance manager
 *
 * This class manages a single game instance and provides static access
 * to game controls and state. It handles the lifecycle of the game engine
 * and coordinates between the game logic and external controllers.
 */
class GameInstance {
 private:
  static inline std::unique_ptr<GameEngine>
      inst;  ///< Singleton game engine instance
  static inline std::unique_ptr<ITimer> timer;  ///< Game timer instance
  static std::unique_ptr<ISnake> snake_create(
      const t_game_config *config);  ///< Factory method for snake
  static std::unique_ptr<IField> field_create(
      const t_game_config *config);  ///< Factory method for field
  static std::unique_ptr<IGameRules>
  rule_create();  ///< Factory method for game rules
  static std::unique_ptr<IPositionGenerator>
  position_generate_create();  ///< Factory method for position generator
  static std::unique_ptr<ITimer> timer_create(
      const t_game_config *config);  ///< Factory method for timer
  static std::unique_ptr<IRecord>
  record_create();                 ///< Factory method for record manager
  bool i;                          ///< Internal initialization flag
  static inline bool isGameReady;  ///< Global game ready state
  static inline bool isGamePause;  ///< Global game pause state

 public:
  /**
   * @brief Constructs a new GameInstance
   * Initializes with default non-ready state
   */
  GameInstance() : i(false) {}

  /**
   * @brief Initializes the game instance with configuration
   * @param config Game configuration parameters
   */
  static void init(const t_game_config *config);

  /**
   * @brief Handles left direction input
   */
  void left();

  /**
   * @brief Handles right direction input
   */
  void right();

  /**
   * @brief Toggles game pause state
   */
  void pause();

  /**
   * @brief Terminates the current game instance
   */
  void terminate();

  /**
   * @brief Gets current game information
   * @return GameInfo_t Current game state information
   */
  GameInfo_t get_game();

  /**
   * @brief Triggers fast game update (speed boost)
   */
  void GoGoFast();
};

}  // namespace s21