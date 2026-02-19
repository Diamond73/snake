#include "snake.hpp"

#include <iostream>

namespace s21 {

SnakeImpl::SnakeImpl(t_Point startPos, Direction startDir, int Lenght) {
  x_dir = 1;
  y_dir = 0;
  for (int i = 0; i < Lenght; i++) {
    startPos.x -= i;
    body.push_back(startPos);
    startPos.x += i;
  }
  currDir = startDir;
  tailSeg = *(--body.end());
}

const std::list<t_Point> &SnakeImpl::getSegments() const { return body; }

t_Point SnakeImpl::getHead() const {
  const t_Point head = *(body.begin());
  return head;
}

t_Point SnakeImpl::getTail() const {
  const t_Point tail = *(--body.end());
  return tail;
}

void SnakeImpl::setDir(Direction newDir) {
  int sinAlfa = 0;
  if (newDir == Direction::LEFT) sinAlfa = 1;
  if (newDir == Direction::RIGHT) sinAlfa = -1;
  int xDir = y_dir * sinAlfa;
  int yDir = -x_dir * sinAlfa;
  x_dir = xDir;
  y_dir = yDir;

  if (x_dir == 1 && y_dir == 0) currDir = Direction::RIGHT;
  if (x_dir == -1 && y_dir == 0) currDir = Direction::LEFT;
  if (x_dir == 0 && y_dir == -1) currDir = Direction::UP;
  if (x_dir == 0 && y_dir == 1) currDir = Direction::DOWN;
}

void SnakeImpl::move() {
  t_Point new_head = *(body.begin());
  tailSeg = *(--body.end());
  switch (currDir) {
    case Direction::UP:
      new_head.y--;
      break;
    case Direction::DOWN:
      new_head.y++;
      break;
    case Direction::LEFT:
      new_head.x--;
      break;
    case Direction::RIGHT:
      new_head.x++;
      break;
    default:
      break;
  }

  body.push_front(new_head);
  body.pop_back();
}

void SnakeImpl::grov() { body.push_back(tailSeg); }

}  // namespace s21