#include "HighScoreWriter.hpp"
namespace s21 {
RecordImpl::RecordImpl() : HighScore(0), name("snake.txt") {
  std::ifstream file(name);
  int number = 0;

  if (file.is_open()) {
    file >> number;
    file.close();
  } else {
    std::cerr << "Не удалось открыть файл для чтения: " << name << std::endl;
  }
  HighScore = number;
}
void RecordImpl::writeHighScore() {
  std::ofstream file(name, std::ios::trunc);

  if (!(file << HighScore)) {
    std::cerr << "Ошибка: не удалось записать число в файл " << name
              << std::endl;
    file.close();
    return;
  }

  file.close();
}
void RecordImpl::checkHighScore(int score) {
  if (HighScore < score) HighScore = score;
}
int RecordImpl::getHighScore() { return HighScore; }

}  // namespace s21