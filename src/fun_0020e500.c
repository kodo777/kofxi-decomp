#include "symbols.h"
#include "divcheck.h"

extern void FUN_0020e230(void *, int, int, int, int, int, int, int, int);

struct E { unsigned short a, b, c, step, d, e; };

/* permclean: removed the new_var alias, the no-op (mode == 4) * 0 and the if + do/while digit count (now a while);
   kept: entries (was new_var2), the typed copy of base: with a cast at the use the addu operands swap (99.9%) */
void FUN_0020e500(int n, int mode, char *base, unsigned short *p)
{
  int step;
  int x;
  int div = 1;
  int digits = 0;
  int pad = 0;
  struct E *entries = (struct E *) base; /* typed copy: a cast at the use swaps the addu operands */
  while (n >= div)
  {
    digits++;
    div *= 10;
  }
  if (digits == 0)
  {
    digits = 1;
  }
  else
  {
    div /= 10;
  }
  step = entries[p[0]].step;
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
  while (pad-- != 0)
  {
    FUN_0020e230(base, p[0], x, p[2], p[3], p[4], p[5], p[6], p[7]);
    x += step;
  }

  while (digits-- != 0)
  {
    FUN_0020e230(base, p[0] + (n / div), x, p[2], p[3], p[4], p[5], p[6], p[7]);
    n %= div;
    div /= 10;
    x += step;
  }
}
