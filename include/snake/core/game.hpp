#pragma once

#include "direction.hpp"
#include "point.hpp"
#include <deque>

namespace snake {

constexpr int kBaseTick = 120;
constexpr int kFinalTick = 45;

class Game
{
public:
  Game() { restart(); }

  void restart();
  void Create_Food();
  int tick_ms() const;

  void AddScore() { score_ += 1; }
  void RefreshScore() { score_ = 0; }

  void Init_SnakeBody();
  bool Snake_Move(Step step);
  bool is_overlapping();

  const auto& food() const { return food_; }
  const auto& snake() const { return snakebody_; }
  const auto& step() const { return step_; }
  int score() const { return score_; }
  bool alive() const { return alive_; }

  void set_step(Step& next) { step_ = next; }
  void set_alive(bool _alive) { alive_ = _alive; }

private:
  std::deque<Cell> snakebody_;
  Cell food_;
  int score_ = 0;
  bool alive_ = true;
  Step step_ = { 0, -1 };
};

}
