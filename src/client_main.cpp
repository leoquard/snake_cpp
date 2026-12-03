#include "snake/ui/input.hpp"
#include "snake/ui/terminal.hpp"
#include <deque>
#include <signal.h>

namespace snake {

struct Cell
{
  int row;
  int col;
};

struct Step
{
  int dr;
  int dc;
};

std::deque<Cell> SnakeBody;

volatile sig_atomic_t go_running = 1;

constexpr int kBoardRows = 16;
constexpr int kBoardCols = 40;
constexpr int kFrameMs = 80;

bool alive = true;

void
Init_SnakeBody()
{
  SnakeBody.push_back({ kBoardRows / 2, kBoardCols / 2 });
  SnakeBody.push_back({ kBoardRows / 2, kBoardCols / 2 + 1 });
  SnakeBody.push_back({ kBoardRows / 2, kBoardCols / 2 + 2 });
}

bool
Snake_Move(Step step)
{
  int nr = SnakeBody.front().row + step.dr;
  int nc = SnakeBody.front().col + step.dc;

  if (nr <= 0 || nr >= kBoardRows - 1 || nc <= 0 || nc >= kBoardCols - 1) {
    return false;
  }

  SnakeBody.push_front({ nr, nc });
  SnakeBody.pop_back();
  return true;
}

void
Draw_SnakeBody(Terminal& term)
{
  for (size_t i = 0; i < SnakeBody.size(); i++) {
    term.move_to(SnakeBody[i].row, SnakeBody[i].col);
    term.put(i == 0 ? "@" : "o");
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
  for (int rows = 0, cols = 0; cols < snake::kBoardCols; cols++) {
    term.move_to(rows, cols);
    if (cols == 0 || cols == snake::kBoardCols - 1) {
      term.put("+");
    } else {
      term.put("-");
    }
  }
  for (int rows = snake::kBoardRows - 1, cols = 0; cols < snake::kBoardCols;
       cols++) {
    term.move_to(rows, cols);
    if (cols == 0 || cols == snake::kBoardCols - 1) {
      term.put("+");
    } else {
      term.put("-");
    }
  }
  for (int rows = 1, cols = 0; rows < snake::kBoardRows - 1; rows++) {
    term.move_to(rows, cols);
    term.put("|");
    term.put(std::string(kBoardCols - 2, ' '));
    term.put("|");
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
