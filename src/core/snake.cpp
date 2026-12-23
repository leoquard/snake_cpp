#include "snake/core/snake.hpp"
#include "snake/core/game.hpp"
#include <deque>

namespace snake {

void
Snake::Init_SnakeBody()
{
  snakebody_.clear();
  snakebody_.push_back({ kGridRows / 2, kGridCols / 2 });
  snakebody_.push_back({ kGridRows / 2, kGridCols / 2 + 1 });
  snakebody_.push_back({ kGridRows / 2, kGridCols / 2 + 2 });
}

bool
Snake::Snake_Move(Step step, Game& game)
{
  const int nr = snakebody_.front().Gridrow + step.dr;
  const int nc = snakebody_.front().Gridcol + step.dc;

  if (nr < 0 || nr >= kGridRows || nc < 0 || nc >= kGridCols) {
    return false;
  }
  snakebody_.push_front({ nr, nc });

  if (game.food() == snakebody_.front()) {
    game.Create_Food(*this);
    game.AddScore();
  } else {
    snakebody_.pop_back();
  }

  for (std::size_t i = 1; i < snakebody_.size(); i++) {
    if (snakebody_.front() == snakebody_[i]) {
      return false;
    }
  }
  return true;
}

bool
Snake::is_overlapping(Game& game)
{
  for (std::size_t i = 0; i < snakebody_.size(); i++) {
    if (snakebody_[i] == game.food())
      return true;
  }
  return false;
}

}
