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
int bullet_cmdJumpIfActorSideMemberValue(unsigned short *arg0, char *arg1)
{
  int s1;
  unsigned short s0;
  unsigned char *new_var;
  unsigned int i;
  unsigned char *ix;
  char *tb;
  int off;
  short cv;
  unsigned char *new_var2;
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
      off = i * 0x248;
      i = (*((unsigned char *) (((char *) (&g_sides[0].b29)) + off))) << 5;
      new_var2 = &g_sides[0].b2a;
      tb = ((char *) (&g_sides[0].member[0].s08)) + off;
      new_var = new_var2;
      s1 = *((short *) (tb + i));
      s1 = s1 + (*((short *) (tb + ((*((unsigned char *) FUN_001482e0_inline((char *) new_var, off))) << 5))));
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
