#include "symbols.h"
extern void FUN_001854f0(unsigned char *p, int v);
extern int side_countRemainingMembers(int v);

/* side_checkPartnerCallRequest 0x1852A0, 144 bytes */
/* desc: Takes a pending partner call request and starts it when all team members remain. */
/* permclean: removed the new_var alias (and the short idx it copied); kept: request declared before side (declared after it, s0 and s1 swap, 98.5%) */
void side_checkPartnerCallRequest(int *arg0)
{
  int request; /* declared first: keeps side in s0 and request in s1 */
  unsigned char *side = (unsigned char *) arg0[4];
  request = side_takePartnerCallRequest(side);
  if (request >= 0)
  {
    int remaining = side_countRemainingMembers(*side);
    if (remaining == g_sides[*side].b05)
    {
      FUN_001854f0(side, request);
    }
  }
}
