#pragma once

#include "point.hpp"
#include "snake/core/snake.hpp"

namespace snake {

class Game
{
public:
  void Create_Food(Snake& snake);
  const Cell& food() const { return food_; }
  int score() const { return score_; }
  void AddScore() { score_ += 1; }
  void RefreshScore() { score_ = 0; }

private:
  Cell food_;
  int score_ = 0;
};

}
