#include "symbols.h"

extern int side_getPointActor(int p);
extern int math_compareOp(int a, int b, int op);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* desc: Script command that jumps when the halfword at +0x08 of the linked actor's side member record passes the comparison. */
int bullet_cmdJumpIfActorMemberValue(unsigned short *a, char *b)
{
  unsigned short v;
  unsigned int idx;
  unsigned int side;
  unsigned int f = (unsigned long long) (*((unsigned int *) (side_getPointActor(*((int *) (b + 0xdc))) + 0xdc)));
  v = a[0];
  if (math_compareOp(g_sides[(f & 0xc) >> 2].member[(f & 0x30) >> 4].s08, (short) a[1], a[2]) & 0xffff)
  {
    actor_requestScriptJump(b, v);
  }
  return 3;
}
