#pragma once
#include "snake/core/direction.hpp"
#include "snake/core/point.hpp"
#include <deque>

namespace snake {

class Game;

class Snake
{
public:
  void Init_SnakeBody();
  bool Snake_Move(Step step, Game& game);
  bool is_overlapping(Game& game);
  const std::deque<Cell>& Get_SnakeBody() const { return snakebody_; }

private:
  std::deque<Cell> snakebody_;
};

}
