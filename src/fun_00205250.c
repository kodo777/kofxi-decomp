#include "symbols.h"
#include "menuctx.h"

extern void FUN_00203a70(unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205250 0x205250, 144 bytes */
static inline unsigned char *FUN_00205250_inline(int arg0, int arg1, int arg2)
{
  return (unsigned char *) ((arg0 + arg1) + arg2);
}

void FUN_00205250(void)
{
  MenuCtx **new_var2;
  int new_var3;
  unsigned int v;
  int a;
  int i;
  char *base;
  int t = g_menuCtx->f65 + ((int) g_menuCtx);
  int new_var;
  if (g_9eb7d0)
  {
    a = *FUN_00205250_inline(g_menuCtx->f5C * 16, t, 0x524);
  }
  else
  {
    a = *FUN_00205250_inline(g_menuCtx->f5C * 16, t, 0x524);
  }
  do
  {
  }
  while (0);
  new_var2 = &g_menuCtx;
  FUN_00203a70(&v, a, g_menuCtx->f64 + 1);
  base = g_9eb7d0 + 0x20400;
  new_var = a;
  i = FUN_00205130(new_var, (*new_var2)->f64 + 1);
  new_var3 = 0;
  ((unsigned int *) base)[i] = v;
  ((unsigned int *) base)[i] ^= new_var3;
}
