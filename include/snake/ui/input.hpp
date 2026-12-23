#pragma once

#include "snake/core/direction.hpp"
#include "terminal.hpp"

namespace snake {

enum class Key
{
  None,
  Quit,
  Up,
  Down,
  Left,
  Right,
  Unknown,
  Refresh
};

Key
decode_key(snake::Terminal& term, int timeout_ms);

inline Step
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
}
