#pragma once

namespace snake {

struct Cell
{
  int Gridrow;
  int Gridcol;
};

constexpr int kGridRows = 40; // 逻辑格子行数
constexpr int kGridCols = 40; // 逻辑格子列数

inline bool
operator==(const Cell& a, const Cell& b)
{
  return a.Gridrow == b.Gridrow && a.Gridcol == b.Gridcol;
}

inline bool
operator!=(const Cell& a, const Cell& b)
{
  return !(a == b);
}

} // namespace snake
