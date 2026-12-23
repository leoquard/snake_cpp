#pragma once

namespace snake {

struct Step
{
  int dr;
  int dc;
};

inline bool
is_none(const Step& next)
{
  return next.dr == 0 && next.dc == 0;
}

inline bool
is_reverse(const Step& step, const Step& next)
{
  return (step.dc == -next.dc && step.dr == -next.dr);
}

}
