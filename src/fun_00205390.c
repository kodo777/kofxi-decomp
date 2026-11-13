#include "symbols.h"
#include "menuctx.h"

extern char *g_9eb7d0;
extern void FUN_00203a70(unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);

/* FUN_00205390 0x205390, 128 bytes */
static inline int FUN_00205390_inline(int arg0)
{
  return arg0 * 4;
}

void FUN_00205390(int a, int b)
{
  unsigned int v;
  char *new_var2;
  char *base;
  int new_var;
  int idx;
  FUN_00203a70(&v, a, b + 1);
  base = g_9eb7d0 + 0x20400;
  new_var = a + ((int) g_menuCtx);
  idx = FUN_00205130((unsigned int) (*((unsigned char *) ((0, ((char *) new_var) + 0x524)))), b + 1);
 goto dummy_label_242940; dummy_label_242940: ;
  new_var2 = FUN_00205390_inline(idx) + base;
  if (a)
  {
    *((unsigned int *) new_var2) = v;
  }
  else
  {
    *((unsigned int *) (FUN_00205390_inline(idx) + base)) = v;
  }
}
