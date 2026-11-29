#include "symbols.h"

/* gfx_flushDrawQueue 0x31E590, 608 bytes */
/* desc: Sorts the draw queue by depth, runs every entry's callback and empties the queue, replaying it while paused. */
void gfx_flushDrawQueue(void)
{
  int swapped;
  int j;
  Ent1da *t;
  if (g_9e9738 == 0)
  {
    g_1da29e8 = g_1da29e0;
  }
  else
  {
    g_1da29e0 = g_1da29e8;
  }
  if (g_1da29e0 == 0)
  {
    return;
  }
  for (j = 0; j < g_1da29e0; j++)
  {
    g_1da47b0[j] = &g_1da4df0[j];
  }

  if (g_1da29e0 > 1)
  {
    int n1 = g_1da29e0 + -1;
    do
    {
      swapped = 0;
      for (j = 0; j < n1; j++)
      {
        Ent1da *n = g_1da47b0[j + 1];
        t = g_1da47b0[j];
        if (((unsigned) t->a) > ((unsigned) n->a))
        {
          g_1da47b0[j] = n;
          swapped = 1;
          g_1da47b0[j + 1] = t;
        }
      }

    }
    while (swapped);
  }
  g_1da47a0 = 0;
  g_1da479c = 0;
  g_1da4798 = 0;
  g_1da4794 = 0;
  g_1da4790 = 0;
  g_1da4780 = 0;
  for (j = 0; j < g_1da29e0; j++)
  {
    g_1da47b0[j]->fn(g_1da47b0[j]);
  }

  g_1da29e0 = 0;
}
