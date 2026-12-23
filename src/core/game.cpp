#include "snake/core/game.hpp"
#include <random>

namespace snake {

void
Game::Create_Food(Snake& snake)
{
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_int_distribution<> FoodGrid(0, kGridCols - 1);

  do {
    food_.Gridrow = FoodGrid(gen);
    food_.Gridcol = FoodGrid(gen);
  } while (snake.is_overlapping(*this));
}

}
