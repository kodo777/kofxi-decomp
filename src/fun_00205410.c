#include "symbols.h"

extern void FUN_00203b00(volatile unsigned int *out, int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205410 0x205410, 160 bytes */
/* permclean: removed the new_var alias (now dst), if (0), the empty statement, t and the unused idx; kept: dst as its own
   statement (stored through directly, the volatile v is read before the FUN_00205130 call and needs one more saved
   register, 77.7%) */
void FUN_00205410(void)
{
  volatile unsigned int v;
  int j;
  int i;
  for (i = 0; i < 12; i++)
  {
    for (j = 1; j < 16; j++)
    {
      char *base;
      unsigned int *dst;
      FUN_00203b00(&v, i, j);
      base = g_9eb7d0 + 0x40800;
      /* dst is its own statement so that the volatile v is read after the call */
      dst = (unsigned int *)(base + FUN_00205130(i + 1, j) * 4);
      *dst = v;
    }
  }
}
