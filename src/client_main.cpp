#include "snake/ui/input.hpp"
#include "snake/ui/terminal.hpp"
#include <deque>
#include <signal.h>

namespace snake {

struct Cell
{
  int Gridrow;
  int Gridcol;
};

struct Step
{
  int dr;
  int dc;
};

std::deque<Cell> SnakeBody;

volatile sig_atomic_t go_running = 1;

constexpr int kGridRows = 40; // 逻辑格子行数
constexpr int kGridCols = 40; // 逻辑格子列数
constexpr int kFrameMs = 80;
constexpr int kCellWidth = 2;

bool alive = true;

int
Screen_rows(int rows)
{
  return rows + 1;
}

int
Screen_cols(int cols)
{
  return kCellWidth * cols + 2;
}

void
Init_SnakeBody()
{
  SnakeBody.push_back({ kGridRows / 2, kGridCols / 2 });
  SnakeBody.push_back({ kGridRows / 2, kGridCols / 2 + 1 });
  SnakeBody.push_back({ kGridRows / 2, kGridCols / 2 + 2 });
}

bool
Snake_Move(Step step)
{
  const int nr = SnakeBody.front().Gridrow + step.dr;
  const int nc = SnakeBody.front().Gridcol + step.dc;

  if (nr < 0 || nr >= kGridRows || nc < 0 || nc >= kGridCols) {
    return false;
  }

  SnakeBody.push_front({ nr, nc });
  SnakeBody.pop_back();
  return true;
}

void
Draw_SnakeBody(Terminal& term)
{
  for (std::size_t i = 0; i < SnakeBody.size(); i++) {
    term.move_to(Screen_rows(SnakeBody[i].Gridrow),
                 Screen_cols(SnakeBody[i].Gridcol));
    term.put(i == 0 ? "\033[33m██\033[0m" : "\033[32m██\033[0m");
  }
}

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
  for (int rows = snake::Screen_rows(snake::kGridRows) + 1, cols = 0;
       cols < snake::Screen_cols(snake::kGridCols) + 2;
       cols++) {
    term.move_to(rows, cols);
    term.put("\033[97m█\033[0m");
  }
  for (int rows = 1, cols = 0; rows < snake::Screen_rows(snake::kGridRows) + 1;
       rows++) {
    term.move_to(rows, cols);
    term.put("\033[97m██\033[0m");
    term.put(std::string(kCellWidth * kGridCols, ' '));
    term.put("\033[97m██\033[0m");
  }
}

Step
Key_Direction(Key key)
{
  switch (key) {
    case Key::Up:
      return { -1, 0 };
    case Key::Down:
      return { +1, 0 };
    case Key::Left:
      return { 0, -1 };
    case Key::Right:
      return { 0, +1 };
    case Key::Quit:
    case Key::None:
    case Key::Unknown:
      break;
  }
  return { 0, 0 };
}
} // namespace snake

int
main()
{
  snake::install_signal_handler();

  snake::Terminal term;

  snake::Step step = { 0, -1 };
  snake::Init_SnakeBody();

  while (snake::go_running) {
    term.begin_frame();

    term.move_to(18, 10);
    term.put("TIME");

    term.move_to(18, 30);
    term.put("SCORE");

    snake::refresh(term);

    if (snake::alive) {
      snake::alive = snake::Snake_Move(step);
    }

    snake::Draw_SnakeBody(term);

    if (!snake::alive) {
      term.move_to(8, 20);
      term.put("GAME OVER!");
    }
    term.present();

    const snake::Key key = snake::decode_key(term, snake::kFrameMs);

    if (key == snake::Key::Quit)
      snake::go_running = 0;

    snake::Step next = snake::Key_Direction(key);

    bool is_none = (next.dr == 0 && next.dc == 0);
    bool is_reverse = (step.dc == -next.dc && step.dr == -next.dr);

    if (!is_none && !is_reverse)
      step = next;
  }

  return 0;
}
