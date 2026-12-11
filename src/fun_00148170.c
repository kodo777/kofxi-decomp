#include "symbols.h"
#include "scene.h"

extern int math_compareOp(int a, int b, int op);
extern int actor_requestScriptJump(void *p, unsigned short v);

/* FUN_00148170 0x148170, 368 bytes */
static inline char *FUN_00148170_inline(char *arg0, int arg1)
{
  return arg0 + arg1;
}

int FUN_00148170(unsigned short *arg0, char *arg1)
{
  int s1;
  unsigned short s0;
  unsigned int i;
  unsigned char *ix;
  char *tb;
  short cv;
  unsigned short op;
  unsigned short kind;
  i = (*((unsigned int *) (arg1 + 0xdc)) & 0xc) >> 2;
  kind = arg0[3];
  s0 = arg0[0];
  cv = arg0[1];
  op = arg0[2];
  switch (kind)
  {
    case 0:
      {
        int k;
        s1 = 0;
        for (k = 1; k < 3; k++) {
          s1 += g_sides[i].member[(&g_sides[i].b28)[k]].s08;
        }
      }
      break;

    case 1:
      ix = (unsigned char *) FUN_00148170_inline((char *) (&g_sides[0].b29), i * 0x248);
      tb = FUN_00148170_inline((char *) (&g_sides[0].member[0].s08), i * 0x248);
      s1 = *((short *) ((ix[0] << 5) + tb));
      break;

    case 2:
      ix = (unsigned char *) FUN_00148170_inline((char *) (&g_sides[0].b2a), i * 0x248);
      tb = FUN_00148170_inline((char *) (&g_sides[0].member[0].s08), i * 0x248);
      s1 = *((short *) ((ix[0] << 5) + tb));
      break;

  }

  if (math_compareOp(s1, cv, op) & 0xffff)
  {
    actor_requestScriptJump(arg1, s0);
  }
  return 4;
}
