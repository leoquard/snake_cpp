#include "snake/core/game.hpp"
#include "snake/core/point.hpp"
#include "snake/ui/Cell.hpp"
#include "snake/ui/draw.hpp"
#include "snake/ui/input.hpp"
#include "snake/ui/terminal.hpp"

#include <signal.h>

namespace snake {

volatile sig_atomic_t go_running = 1;

void
on_signal(int)
{
  go_running = 0;
}

void
install_signal_handler()
{
  struct sigaction sig{};

  sig.sa_handler = on_signal;
  sigemptyset(&sig.sa_mask);

  sig.sa_flags = 0;

  ::sigaction(SIGINT, &sig, nullptr);
  ::sigaction(SIGTERM, &sig, nullptr);
}

void
refresh(Terminal& term)
{
  for (int rows = 0, cols = 0; cols < snake::Screen_cols(snake::kGridCols) + 2;
       cols++) {
    term.move_to(rows, cols);
    term.put("\033[97m█\033[0m");
  }
  for (int rows = snake::Screen_rows(snake::kGridRows), cols = 0;
       cols < snake::Screen_cols(snake::kGridCols) + 2;
       cols++) {
    term.move_to(rows, cols);
    term.put("\033[97m█\033[0m");
  }
  for (int rows = 1, cols = 0; rows < snake::Screen_rows(snake::kGridRows);
       rows++) {
    term.move_to(rows, cols);
    term.put("\033[97m██\033[0m");
    term.put(std::string(kCellWidth * kGridCols, ' '));
    term.put("\033[97m██\033[0m");
  }
}

} // namespace snake

int
main()
{
  snake::install_signal_handler();

  snake::Terminal term;
  snake::Game game;
  snake::Draw draw;

  while (snake::go_running) {
    term.begin_frame();

    snake::refresh(term);

    draw.Draw_Food(term, game);

    draw.Draw_HUD(term, game);

    if (game.alive()) {
      game.set_alive(game.Snake_Move(game.step()));
    }

    draw.Draw_SnakeBody(term, game);

    const snake::Key key = snake::decode_key(term, game.tick_ms());

    if (!game.alive()) {
      term.move_to(20, 37);
      term.put("GAME OVER!");

      if (key == snake::Key::Refresh) {
        game.restart();
      }
    }

    term.present();

    if (key == snake::Key::Quit)
      snake::go_running = 0;

    snake::Step next = snake::Key_Direction(key);
    if (!snake::is_none(next) && !snake::is_reverse(game.step(), next))
      game.set_step(next);
  }

  return 0;
}
