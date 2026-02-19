#include "timer.hpp"
namespace s21 {
void TimerImpl::setTime(int timePeriod) { timer = timePeriod; }

bool TimerImpl::areYouReadySon() {
  auto period = clock::now() - lastUpdate;
  bool res = false;
  if (period >= std::chrono::milliseconds(timer)) {
    res = true;
    lastUpdate = clock::now();
  }

  return res;
}
int TimerImpl::getTimer() { return timer; }
int TimerImpl::getSecondTimer() { return secondTimer; }
void TimerImpl::setSecondTimer(int time) { secondTimer = time; }
}  // namespace s21