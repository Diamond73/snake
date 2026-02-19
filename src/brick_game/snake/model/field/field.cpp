#include "field.hpp"
namespace s21 {
FieldInp::FieldInp(int r, int c) : rows(r), cols(c) {
  data = std::make_unique<CellType[]>(rows * cols);
  row_ptrs = std::make_unique<CellType *[]>(rows);
  for (int i = 0; i < rows; i++) {
    row_ptrs[i] = &data[i * cols];
  }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      data[i * cols + j] = CellType::EMPTY;
    }
  }
}

int **FieldInp::forView() const {
  int **field = reinterpret_cast<int **>(row_ptrs.get());
  return field;
}

int FieldInp::getHeight() const { return rows; }
int FieldInp::getWidth() const { return cols; }

CellType FieldInp::getCell(const t_Point &point) const {
  return data[point.y * cols + point.x];
}
void FieldInp::setCell(const t_Point &point, CellType type) {
  data[point.y * cols + point.x] = type;
}

void FieldInp::clear() {
  for (int i = 0; i < this->getHeight(); i++) {
    for (int j = 0; j < this->getHeight(); j++) {
      this->setCell({j, i}, CellType::EMPTY);
    }
  }
}

}  // namespace s21