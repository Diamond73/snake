#include "PositionGenerator.hpp"

#include <iostream>

namespace s21 {
t_Point PositionGeneratorImpl::generatePosForCell(CellType type,
                                                  t_Point prevPoint) {
  if (type == CellType::WALL) {
    int i = 0;
    int j = 0;
    t_Point zeroPoint = {0, 0};
    if (prevPoint == zeroPoint) {
      i = 0;
      j = 0;
    }
    if (prevPoint.x == 0 && prevPoint.y != 21) i = 1;
    if (prevPoint.x != 11 && prevPoint.y == 21) j = 1;
    if (prevPoint.x == 11 && prevPoint.y != 0) i = -1;
    if (prevPoint.x >= 1 && prevPoint.y == 0) j = -1;

    prevPoint.x += j;
    prevPoint.y += i;
    // printf("%d %d\n", prevPoint.x, prevPoint.y);
  }
  if (type == CellType::FOOD) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(1, 1000);
    int dist_from_head = (dist(gen)) % (freeCell.size() + 1);
    auto begin = freeCell.begin();
    for (int i = 0; i < dist_from_head; i++) {
      ++begin;
    }

    prevPoint = *begin;
  }
  return prevPoint;
}

void PositionGeneratorImpl::delCell(t_Point cell) { freeCell.remove(cell); }
void PositionGeneratorImpl::addCell(t_Point cell) { freeCell.push_front(cell); }

int PositionGeneratorImpl::getSize() { return freeCell.size(); }

}  // namespace s21