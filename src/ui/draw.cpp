#include "snake/ui/draw.hpp"
#include "snake/core/game.hpp"
#include "snake/core/snake.hpp"
#include "snake/ui/Cell.hpp"

namespace snake {

void
Draw::Draw_SnakeBody(Terminal& term, const Snake& snake)
{
  const auto& body = snake.Get_SnakeBody();
  for (std::size_t i = 0; i < body.size(); i++) {
    term.move_to(Screen_rows(body[i].Gridrow), Screen_cols(body[i].Gridcol));
    term.put(i == 0 ? "\033[33m██\033[0m" : "\033[32m██\033[0m");
  }
}

void
Draw::Draw_Food(Terminal& term, const Game& game)
{
  const auto& food_ = game.food();
  term.move_to(Screen_rows(food_.Gridrow), Screen_cols(food_.Gridcol));
  term.put("\U0001F534");
}

void
Draw::Draw_HUD(Terminal& term, const Game& game)
{
  term.move_to(Screen_rows(44), 22);
  term.put("TIME");

  term.move_to(Screen_rows(44), 66);
  term.put("SCORE：" + std::to_string(game.score()));
}

}
