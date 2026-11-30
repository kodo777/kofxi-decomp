#include "symbols.h"
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);

extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(char *obj, unsigned short a);

/* bullet_cmdJumpIfOffsetInRange 0x1449B0, 512 bytes */
/* desc: Script command that jumps when both values at +0x430 and +0x432 pass their comparisons with the given limits, drawing the
 * range in debug mode. */
int bullet_cmdJumpIfOffsetInRange(unsigned short *p, char *obj)
{
  unsigned short a;
  unsigned short b;
  short w;
  char **new_var;
  short h;
  int r1;
  int r2;
  a = p[0];
  w = (short) (p[3] * (*((float *) (obj + 0x90))));
  b = p[4];
  h = (short) (p[5] * (*((float *) (obj + 0x94))));
  r1 = math_compareOp(*((short *) (obj + 0x430)), w, p[2]) & 0xffff;
  r2 = math_compareOp(*((short *) (obj + 0x432)), h, b) & 0xffff;
  if ((r1 != 0) && (r2 != 0))
  {
    actor_requestScriptJump(*(new_var = &obj), a);
  }
  if (g_9ba208 & 0x800)
  {
    float v[10];
    v[0] = *((short *) obj);
    v[2] = *((short *) obj);
    v[4] = (*((short *) obj)) + (w * (*((float *) (obj + 0x90))));
    v[6] = (*((short *) obj)) + (w * (*((float *) (obj + 0x90))));
    v[8] = *((short *) obj);
    v[1] = *((short *) (obj + 2));
    v[3] = (*((short *) (obj + 2))) + (h * (*((float *) (obj + 0x94))));
    v[5] = (*((short *) (obj + 2))) + (h * (*((float *) (obj + 0x94))));
    v[7] = *((short *) (obj + 2));
    v[9] = *((short *) (obj + 2));
    FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *((float *) (obj + 4)));
  }
  return 6;
}
