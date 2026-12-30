#include "symbols.h"
#include "scene.h"

typedef struct { char pad[0xdc]; unsigned int id; } AA;
extern AA *side_getPointActor(int);
extern int math_compareOp(int a, int b, int op);
extern int actor_requestScriptJump(void *p, unsigned short v);

/* bullet_cmdJumpIfActorSideMemberValue 0x1482e0, 400 bytes */
static inline char *FUN_001482e0_inline(char *arg0, int arg1)
{
  return arg0 + arg1;
}

/* desc: Script command that jumps when the value of a selected member (or the sum of two) on the linked actor's side passes the
 * comparison. */
/* permclean: removed the new_var/new_var2 aliases, off and the reuse of i as a member offset (case 0 is now a sum of two s08
 * fields); kept: ix through FUN_001482e0_inline in case 0, as in cases 1 and 2 (it forms the address of b29 first; as a plain
 * g_sides[i].b29 index the b29 and s08 addresses swap registers, 99.6%) */
int bullet_cmdJumpIfActorSideMemberValue(unsigned short *arg0, char *arg1)
{
  int s1;
  unsigned short s0;
  unsigned int i;
  unsigned char *ix;
  char *tb;
  short cv;
  unsigned short op;
  unsigned short kind;
  i = (side_getPointActor(*((int *) (arg1 + 0xdc)))->id & 0xc) >> 2;
  kind = arg0[3];
  s0 = arg0[0];
  cv = arg0[1];
  op = arg0[2];
  switch (kind)
  {
    case 0:
      ix = (unsigned char *) FUN_001482e0_inline((char *) (&g_sides[0].b29), i * 0x248);
      s1 = g_sides[i].member[ix[0]].s08 + g_sides[i].member[g_sides[i].b2a].s08;
      break;

    case 1:
      ix = (unsigned char *) FUN_001482e0_inline((char *) (&g_sides[0].b29), i * 0x248);
      tb = FUN_001482e0_inline((char *) (&g_sides[0].member[0].s08), i * 0x248);
      s1 = *((short *) ((ix[0] << 5) + tb));
      break;

    case 2:
      ix = (unsigned char *) FUN_001482e0_inline((char *) (&g_sides[0].b2a), i * 0x248);
      tb = FUN_001482e0_inline((char *) (&g_sides[0].member[0].s08), i * 0x248);
      s1 = *((short *) ((ix[0] << 5) + tb));
      break;

  }

  if (math_compareOp(s1, cv, op) & 0xffff)
  {
    actor_requestScriptJump(arg1, s0);
  }
  return 4;
}
