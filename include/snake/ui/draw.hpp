#pragma once
#include "snake/core/game.hpp"
#include "snake/core/snake.hpp"
#include "snake/ui/terminal.hpp"

namespace snake {

class Draw
{
public:
  void Draw_SnakeBody(Terminal& term, const Snake& snake);
  void Draw_Food(Terminal& term, const Game& game);
  void Draw_HUD(Terminal& term, const Game& game);
};

}
