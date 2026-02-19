#include "Engine.hpp"

namespace s21 {
QtWindow::QtWindow(QWidget *parent) : QWidget(parent) {}

void QtWindow::init(int rows, int cols) {
  row = rows;
  col = cols;
  setWindowTitle("TOG");
  int tileSize = 20;
  int spacing = 1;
  int margin = 5;

  int windowWidth = margin * 2 + cols * tileSize + (cols - 1) * spacing +
                    150;  // Добавили место для текста
  int windowHeight = margin * 2 + rows * tileSize + (rows - 1) * spacing;
  setFixedSize(windowWidth, windowHeight);

  tiles.clear();
  tiles.resize(rows);

  // Создаем основной горизонтальный layout
  QHBoxLayout *mainLayout = new QHBoxLayout(this);

  // Создаем виджет для игрового поля с grid layout
  QWidget *gameFieldWidget = new QWidget(this);
  auto *gridLayout = new QGridLayout(gameFieldWidget);
  gridLayout->setSpacing(spacing);
  gridLayout->setContentsMargins(margin, margin, margin, margin);

  for (int i = 0; i < rows; i++) {
    tiles[i].resize(cols);
    for (int j = 0; j < cols; j++) {
      QLabel *label = new QLabel();
      label->setFixedSize(tileSize, tileSize);
      label->setAlignment(Qt::AlignCenter);
      label->setStyleSheet(QString("background-color: %1; "
                                   "border: 1px solid black; "
                                   "font-size: 10px;")
                               .arg((QString) "lightgrey"));
      gridLayout->addWidget(label, i, j);
      tiles[i][j] = label;
    }
  }

  gameFieldWidget->setLayout(gridLayout);
  mainLayout->addWidget(gameFieldWidget);

  // Создаем виджет для текста справа
  QWidget *textWidget = new QWidget(this);
  QVBoxLayout *textLayout = new QVBoxLayout(textWidget);

  // === СТАТИСТИКА ИГРЫ ===
  // Максимальный счет
  QWidget *maxScoreWidget = new QWidget(this);
  QHBoxLayout *maxScoreLayout = new QHBoxLayout(maxScoreWidget);
  QLabel *maxScoreLabel = new QLabel("Рекорд:");
  maxScoreLabel->setStyleSheet("font-weight: bold;");
  maxScoreValue = new QLabel("0");
  maxScoreLayout->addWidget(maxScoreLabel);
  maxScoreLayout->addWidget(maxScoreValue);
  maxScoreLayout->addStretch();
  textLayout->addWidget(maxScoreWidget);

  // Текущий счет
  QWidget *scoreWidget = new QWidget();
  QHBoxLayout *scoreLayout = new QHBoxLayout(scoreWidget);
  QLabel *scoreLabel = new QLabel("Счет:");
  scoreLabel->setStyleSheet("font-weight: bold;");
  scoreValue = new QLabel("0");
  scoreLayout->addWidget(scoreLabel);
  scoreLayout->addWidget(scoreValue);
  scoreLayout->addStretch();
  textLayout->addWidget(scoreWidget);

  // Уровень
  QWidget *levelWidget = new QWidget(this);
  QHBoxLayout *levelLayout = new QHBoxLayout(levelWidget);
  QLabel *levelLabel = new QLabel("Уровень:");
  levelLabel->setStyleSheet("font-weight: bold;");
  levelValue = new QLabel("1");
  levelLayout->addWidget(levelLabel);
  levelLayout->addWidget(levelValue);
  levelLayout->addStretch();
  textLayout->addWidget(levelWidget);

  // Скорость
  QWidget *speedWidget = new QWidget(this);
  QHBoxLayout *speedLayout = new QHBoxLayout(speedWidget);
  QLabel *speedLabel = new QLabel("Скорость:");
  speedLabel->setStyleSheet("font-weight: bold;");
  speedValue = new QLabel("250");
  speedLayout->addWidget(speedLabel);
  speedLayout->addWidget(speedValue);
  speedLayout->addStretch();
  textLayout->addWidget(speedWidget);

  // Добавляем разделитель
  textLayout->addSpacing(10);

  // === СЛЕДУЮЩАЯ ТЕТРАМИНО ===
  QLabel *nextLabel = new QLabel("Следующая:");
  nextLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
  textLayout->addWidget(nextLabel);

  // Виджет для отображения следующей тетрамино
  QWidget *nextTetraminoWidget = new QWidget(this);
  QGridLayout *nextGridLayout = new QGridLayout(nextTetraminoWidget);
  nextGridLayout->setSpacing(spacing);
  nextGridLayout->setContentsMargins(5, 5, 5, 5);

  // Создаем сетку 4x4 для отображения следующей тетрамино
  int nextTileSize = 18;  // Чуть меньше, чем основные плитки
  nextTetramino.clear();
  nextTetramino.resize(4);

  for (int i = 0; i < 4; i++) {
    nextTetramino[i].resize(4);
    for (int j = 0; j < 4; j++) {
      QLabel *label = new QLabel(this);
      label->setFixedSize(nextTileSize, nextTileSize);
      label->setAlignment(Qt::AlignCenter);
      label->setStyleSheet(
          QString("background-color: %1; "
                  "border: 1px solid gray;")
              .arg((QString) "white"));  // Начальный цвет - белый
      nextGridLayout->addWidget(label, i, j);
      nextTetramino[i][j] = label;
    }
  }

  // Центрируем виджет с тетрамино
  QHBoxLayout *nextContainerLayout = new QHBoxLayout(this);
  nextContainerLayout->addStretch();
  nextContainerLayout->addWidget(nextTetraminoWidget);
  nextContainerLayout->addStretch();

  textLayout->addLayout(nextContainerLayout);
  textLayout->addSpacing(10);

  // Пример текстовых элементов
  QLabel *titleLabel = new QLabel("Команды:");
  titleLabel->setStyleSheet(
      "font-weight: bold; font-size: 12px; margin-bottom: 10px;");

  QTextEdit *infoText =
      new QTextEdit();  // Используем QTextEdit для многострочного текста
  infoText->setFocusPolicy(Qt::NoFocus);
  infoText->setReadOnly(true);
  infoText->setMaximumWidth(140);
  infoText->setMinimumWidth(140);
  infoText->setPlainText(
      "Arrow down for fall don't work in snake game\n"
      "Arrow left for move left\n"
      "Arrow left for move right\n"
      "space for rotate or speed in snake\n"
      "P for pause");

  // Метод для обновления текста (можно вызывать извне)
  comandsInstruction = infoText;  // Сохраняем указатель как член класса

  textLayout->addWidget(titleLabel);
  textLayout->addWidget(infoText);
  textLayout->addStretch();  // Растягиваемое пространство

  textWidget->setLayout(textLayout);
  mainLayout->addWidget(textWidget);

  mainLayout->setStretch(0, 7);
  mainLayout->setStretch(1, 3);

  setLayout(mainLayout);
  show();
}
enum UserAction_t QtWindow::getLastUserAction() {
  enum UserAction_t action = lastKey;
  lastKey = UserAction_t::Up;
  return action;
}

void QtWindow::keyPressEvent(QKeyEvent *event) {
  switch (event->key()) {
    case Qt::Key_R:
      lastKey = UserAction_t::Start;
      break;
    case Qt::Key_Left:
      lastKey = UserAction_t::Left;
      break;
    case Qt::Key_Right:
      lastKey = UserAction_t::Right;
      break;
    case Qt::Key_Space:
      lastKey = UserAction_t::Action;
      break;
    case Qt::Key_Q:
      lastKey = UserAction_t::Terminate;
      break;
    case Qt::Key_P:
      lastKey = UserAction_t::Pause;
      break;
    case Qt::Key_Down:
      lastKey = UserAction_t::Down;
      break;
    default:
      lastKey = UserAction_t::Up;
      QWidget::keyPressEvent(event);
      return;
  }
  event->accept();
}
void QtWindow::updateTile(int **field) {
  for (int i = 0; i < row; i++) {
    for (int j = 0; j < col; j++) {
      QString color = "gray";
      switch (field[i][j]) {
        case 1:
          color = "blue";
          break;
        case 2:
          color = "green";
          break;
        case 3:
          color = "red";
          break;
        default:
          break;
      }
      tiles[i][j]->setStyleSheet(QString("background-color: %1; "
                                         "border: 1px solid black; "
                                         "font-size: 10px;")
                                     .arg(color));
    }
  }
  this->update();
}

void QtWindow::updateMaxScore(int maxScore) {
  maxScoreValue->setText(QString::number(maxScore));
}
void QtWindow::updateScore(int score) {
  scoreValue->setText(QString::number(score));
}
void QtWindow::updateLevel(int level) {
  levelValue->setText(QString::number(level));
}
void QtWindow::updateSpeed(int speed) {
  speedValue->setText(QString::number(speed));
}

void QtWindow::updatePause(int pause) {
  QString status;

  switch (pause) {
    case 0:  // Обычно 0 - игра не запущена/остановлена
      status = "Begin";
      break;
    case 1:  // 1 - игра в процессе
      status = "Life";
      break;
    case 2:  // 2 - пауза
      status = "Pause";
      break;
    case 3:  // 3 - может быть другая фаза (например, завершение)
      status = "EndOfJourney";
      break;
    default:
      status = "42";
      break;
  }

  setWindowTitle("TOG - " + status);
  update();
}

void QtWindow::updateNextTetramino(int **next) {
  // Проходим по всем клеткам 4x4
  for (int i = 1; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      // Проверяем значение в массиве
      if (next[i][j]) {
        nextTetramino[i][j]->setStyleSheet(
            "background-color: red; border: 1px solid black;");
      } else {
        nextTetramino[i][j]->setStyleSheet(
            "background-color: white; border: 1px solid gray;");
      }
    }
  }
}

}  // namespace s21