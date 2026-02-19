#include "Instance.hpp"

#include <iostream>

#include "../UIEngine/Engine.hpp"
namespace s21 {
QtInstance &QtInstance::inst() {
  static QtInstance instance;
  return instance;
}

QtInstance::QtInstance(QObject *parent) : QObject(parent) {}

QtInstance::~QtInstance() {
  // shutdown();
}

void QtInstance::init(int rows, int cols, int argc, char *argv[]) {
  this->argc = argc;
  this->argv = argv;
  app = std::make_unique<QApplication>(this->argc, this->argv);
  window = std::make_unique<QtWindow>();
  window->init(rows, cols);
  window->show();
}

enum UserAction_t QtInstance::getButtons() {
  return window->getLastUserAction();
}

void QtInstance::updateDisplay(GameInfo_t state) {
  if (!window) {
    return;
  }
  if (state.pause == 1) {
    window->updateTile(state.field);
    window->updateScore(state.score);
    window->updateMaxScore(state.high_score);
    window->updateLevel(state.level);
    window->updateSpeed(state.speed);
  }
  if (state.pause == 1 && state.next != NULL) {
    window->updateNextTetramino(state.next);
  }
  window->updatePause(state.pause);
  app->processEvents(QEventLoop::AllEvents);
  QApplication::processEvents();
}

void QtInstance::shutdown() {
  if (isShutDown) return;

  if (window) {
    window->hide();
    window.reset();
  }

  if (app) {
    // Прогоняем оставшиеся события отрисовки и удаления
    app->processEvents();
    app->sendPostedEvents(nullptr, QEvent::DeferredDelete);
    app->quit();

    // Удаляем сам объект QApplication
    app.reset();
  }
  isShutDown = true;
}
}  // namespace s21