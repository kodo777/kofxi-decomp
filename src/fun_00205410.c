#include "symbols.h"

extern void FUN_00203b00(volatile unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205410 0x205410, 160 bytes */
void FUN_00205410(void)
{
  volatile unsigned int v;
  char *new_var;
  int j;
  int i;
  for (i = 0; i < 12; i++)
  {
    for (j = 1; j < 16; j++)
    {
      char *base;
      int idx;
      unsigned int t;
 if (0) { }
      FUN_00203b00(&v, i, j);
      base = g_9eb7d0 + 0x40800;
      new_var = base + (FUN_00205130(i + 1, j) * 4);
      ;
      t = v;
      *((unsigned int *) new_var) = t;
    }

  }

}
