#include "symbols.h"
extern void FUN_001854f0(unsigned char *p, int v);
extern int side_countRemainingMembers(int v);

/* side_checkPartnerCallRequest 0x1852A0, 144 bytes */
/* desc: Takes a pending partner call request and starts it when all team members remain. */
void side_checkPartnerCallRequest(int *arg0)
{
  int new_var;
  unsigned char *p = (unsigned char *) arg0[4];
  short idx = side_takePartnerCallRequest(p);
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
