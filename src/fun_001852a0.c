#include "symbols.h"
extern void FUN_001854f0(unsigned char *p, int v);
extern int side_countRemainingMembers(int v);

/* FUN_001852a0 0x1852A0, 144 bytes */
void FUN_001852a0(int *arg0)
{
  int new_var;
  unsigned char *p = (unsigned char *) arg0[4];
  short idx = FUN_00185330(p);
  new_var = idx;
  if (new_var >= 0)
  {
    int r = side_countRemainingMembers(*p);
    if (r == g_sides[*p].b05)
    {
      FUN_001854f0(p, new_var);
    }
  }
}
