#include "symbols.h"

/* task_initPool 0x155A10, 320 bytes */
void task_initPool(void)
{
  Blk *new_var;
  Ent *new_var2;
  Blk *new_var4;
  int i;
  Blk *b;
  Blk *new_var3;
  for (i = 0; i < 256; i++)
  {
    g_9b0be0[i].f22 = 0;
    g_9b07e0[i] = (new_var2 = &g_9b0be0[i]);
  }

  for (i = 0; i < 256; i++)
  {
    g_9affd0[i][0] = 0;
    g_9affd0[i][1] = 0;
  }

  b = &g_92f7c0;
  new_var3 = (new_var = b);
  new_var4 = (Blk *) mem_setWords(b, 0, 0x20202);
  b = new_var4;
  new_var3->a = 0;
  new_var->b = 0x80808;
  g_92f7b8 = new_var;
  g_9b07d0 = 0;
}
