#include "symbols.h"
#include "menuctx.h"
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205250 0x205250, 144 bytes */
static inline unsigned char *FUN_00205250_inline(int arg0, int arg1, int arg2)
{
  return (unsigned char *) ((arg0 + arg1) + arg2);
}

/* permclean: the aliases (new_var, new_var2), the ^= 0 store, the do/while(0), the if/else with identical arms and the inline
   helper call removed (address formed as in FUN_002054b0, store as in FUN_002052e0); kept: nothing */
void FUN_00205250(void)
{
  unsigned int v;
  MenuCtx *c = g_menuCtx;
  unsigned int col = c->f65;
  unsigned char *p = (unsigned char *) (col + (unsigned int) c);
  int row = c->f5C << 4;
  int a = *(p + row + 0x524);
  char *base;
  char *dst;
  FUN_00203a70(&v, a, c->f64 + 1);
  base = g_9eb7d0 + 0x20400;
  dst = base + FUN_00205130(a, g_menuCtx->f64 + 1) * 4;
  *(unsigned int *) dst = v;
}
