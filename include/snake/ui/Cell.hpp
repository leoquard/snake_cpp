#pragma once

namespace snake {

constexpr int kCellWidth = 2;

inline int
Screen_rows(int rows)
{
  return rows + 1;
}

inline int
Screen_cols(int cols)
{
  return kCellWidth * cols + 2;
}

} // namespace snake
