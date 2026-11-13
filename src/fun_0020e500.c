#include "symbols.h"
#include "divcheck.h"

extern void FUN_0020e230(void *, int, int, int, int, int, int, int, int);

struct E { unsigned short a, b, c, step, d, e; };

void FUN_0020e500(int n, int mode, char *base, unsigned short *p)
{
  char *new_var;
  int step;
  int x;
  int div = 1;
  int digits = (mode == 4) * 0;
  struct E *new_var2;
  int pad = 0;
  new_var2 = (struct E *) base;
  if (n > 0)
  {
    do
    {
      digits++;
      div *= 10;
    }
    while (n >= div);
  }
  if (digits == 0)
  {
    digits = 1;
  }
  else
  {
    div /= 10;
  }
  step = new_var2[p[0]].step;
  x = p[1];
  if (mode == 4)
  {
    x -= step * digits;
  }
  if (mode == 7)
  {
    pad = 2 - digits;
  }
  if (mode == 8)
  {
    pad = 3 - digits;
  }
  while ((pad--) != 0)
  {
    new_var = base;
    FUN_0020e230(new_var, p[0], x, p[2], p[3], p[4], p[5], p[6], p[7]);
    x += step;
  }

  while ((digits--) != 0)
  {
    FUN_0020e230(base, p[0] + (n / div), x, p[2], p[3], p[4], p[5], p[6], p[7]);
    n = n % div;
    div /= 10;
    x += step;
  }

}
