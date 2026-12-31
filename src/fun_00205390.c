#include "symbols.h"
#include "menuctx.h"

extern char *g_9eb7d0;

/* FUN_00205390 0x205390, 128 bytes */
static inline int FUN_00205390_inline(int arg0)
{
  return arg0 * 4;
}

/* permclean: the aliases (new_var, new_var2), the comma expression, the goto, the if/else with identical arms and the inline helper
   call removed (table read as g_menuCtx->tbl[a], store as in FUN_002052e0); kept: dst, the named store address (with the address
   formed inside the store, v and the address swap v1/a0, 99.0%) */
void FUN_00205390(int a, int b)
{
  unsigned int v;
  char *base;
  char *dst;
  FUN_00203a70(&v, a, b + 1);
  base = g_9eb7d0 + 0x20400;
  dst = base + FUN_00205130(g_menuCtx->tbl[a], b + 1) * 4;
  *(unsigned int *) dst = v;
}
