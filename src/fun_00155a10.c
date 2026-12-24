#include "symbols.h"

/* task_initPool 0x155A10, 320 bytes */
/* permclean: the loop alias was not load-bearing; the two copies of b (q = p = b) and the unused result of mem_setWords
   are: without them the stores fold back to absolute g_92f7c0 addresses and b leaves s0 (86.8-88.0%) */
void task_initPool(void)
{
  int i;
  Blk *b;
  Blk *p;
  Blk *q;
  for (i = 0; i < 256; i++)
  {
    g_9b0be0[i].f22 = 0;
    g_9b07e0[i] = &g_9b0be0[i];
  }

  for (i = 0; i < 256; i++)
  {
    g_9affd0[i][0] = 0;
    g_9affd0[i][1] = 0;
  }

  b = &g_92f7c0;
  q = p = b;
  b = (Blk *) mem_setWords(b, 0, 0x20202);
  q->a = 0;
  p->b = 0x80808;
  g_92f7b8 = p;
  g_9b07d0 = 0;
}
