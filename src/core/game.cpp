#include "snake/core/game.hpp"
#include <random>

namespace snake {

void
Game::restart()
{
  Init_SnakeBody();

  Create_Food();

  alive_ = true;

  step_ = { 0, -1 };

  RefreshScore();
}

int
Game::tick_ms() const
{
  int ms = (kBaseTick - score_ * 4) > kFinalTick ? (kBaseTick - score_ * 4)
                                                 : kFinalTick;
  return ms;
}

void
Game::Create_Food()
{
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_int_distribution<> FoodGrid(0, kGridCols - 1);

  do {
    food_.Gridrow = FoodGrid(gen);
    food_.Gridcol = FoodGrid(gen);
  } while (is_overlapping());
}

void
Game::Init_SnakeBody()
{
  snakebody_.clear();
  snakebody_.push_back({ kGridRows / 2, kGridCols / 2 });
  snakebody_.push_back({ kGridRows / 2, kGridCols / 2 + 1 });
  snakebody_.push_back({ kGridRows / 2, kGridCols / 2 + 2 });
}

bool
Game::Snake_Move(Step step)
{
  const int nr = snakebody_.front().Gridrow + step.dr;
  const int nc = snakebody_.front().Gridcol + step.dc;

  if (nr < 0 || nr >= kGridRows || nc < 0 || nc >= kGridCols) {
    return false;
  }
  snakebody_.push_front({ nr, nc });

  if (food() == snakebody_.front()) {
    Create_Food();
    AddScore();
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
Game::is_overlapping()
{
  for (std::size_t i = 0; i < snakebody_.size(); i++) {
    if (snakebody_[i] == food())
      return true;
  }
  return false;
}

}
