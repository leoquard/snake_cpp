#include "snake/ui/input.hpp"
#include "snake/ui/terminal.hpp"
#include <deque>
#include <random>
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

bool
operator==(const Cell& a, const Cell& b)
{
  return a.Gridrow == b.Gridrow && a.Gridcol == b.Gridcol;
}

std::deque<Cell> SnakeBody;
Cell Food;
int Score = 0;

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

bool
is_overlapping()
{
  for (std::size_t i = 0; i < SnakeBody.size(); i++) {
    if (SnakeBody[i] == Food)
      return true;
  }
  return false;
}

void
Create_Food()
{
  static std::random_device rd;
  static std::mt19937 gen(rd());
  std::uniform_int_distribution<> FoodGrid(0, kGridCols - 1);

  do {
    Food.Gridrow = FoodGrid(gen);
    Food.Gridcol = FoodGrid(gen);
  } while (is_overlapping());
}

void
Draw_Food(Terminal& term)
{
  term.move_to(Screen_rows(Food.Gridrow), Screen_cols(Food.Gridcol));
  term.put("\U0001F534");
}

void
Init_SnakeBody()
{
  SnakeBody.clear();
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

  if (Food == SnakeBody.front()) {
    Create_Food();
    Score++;
  } else {
    SnakeBody.pop_back();
  }

  for (std::size_t i = 1; i < SnakeBody.size(); i++) {
    if (SnakeBody.front() == SnakeBody[i]) {
      return false;
    }
  }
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
Draw_HUD(Terminal& term)
{
  term.move_to(Screen_rows(44), 22);
  term.put("TIME");

  term.move_to(Screen_rows(44), 66);
  term.put("SCORE：" + std::to_string(Score));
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
    case Key::Refresh:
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

  snake::Create_Food();

  while (snake::go_running) {
    term.begin_frame();

    snake::refresh(term);

    snake::Draw_Food(term);

    snake::Draw_HUD(term);

    if (snake::alive) {
      snake::alive = snake::Snake_Move(step);
    }

    snake::Draw_SnakeBody(term);

    const snake::Key key = snake::decode_key(term, snake::kFrameMs);

    if (!snake::alive) {
      term.move_to(20, 37);
      term.put("GAME OVER!");

      if (key == snake::Key::Refresh) {
        snake::Init_SnakeBody();

        snake::Create_Food();

        snake::alive = true;

        step = { 0, -1 };

        snake::Score = 0;
      }
    }

    term.present();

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
