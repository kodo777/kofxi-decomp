#include "symbols.h"
extern void FUN_003046e0(int col, int z, float *v, int n, float a, float b);

extern int math_compareOp(int a, int b, int op);
extern void actor_requestScriptJump(char *obj, unsigned short a);

/* bullet_cmdJumpIfOffsetInRange 0x1449B0, 512 bytes */
/* desc: Script command that jumps when both values at +0x430 and +0x432 pass their comparisons with the given limits, drawing the
 * range in debug mode. */
/* permclean: removed the new_var alias of &obj and the assignment inside the call (the debug draw now reads the x/y scale through
 * a pointer, which gives the same float registers); kept: nothing */
int bullet_cmdJumpIfOffsetInRange(unsigned short *p, char *obj)
{
  unsigned short target = p[0];
  short limitX = (short) (p[3] * *(float *) (obj + 0x90));
  unsigned short opY = p[4];
  short limitY = (short) (p[5] * *(float *) (obj + 0x94));
  int passX = math_compareOp(*(short *) (obj + 0x430), limitX, p[2]) & 0xffff;
  int passY = math_compareOp(*(short *) (obj + 0x432), limitY, opY) & 0xffff;
  if (passX != 0 && passY != 0)
  {
    actor_requestScriptJump(obj, target);
  }
  if (g_9ba208 & 0x800)
  {
    float v[10];
    float *scale = (float *) (obj + 0x90);
    v[0] = *(short *) obj;
    v[2] = *(short *) obj;
    v[4] = *(short *) obj + limitX * scale[0];
    v[6] = *(short *) obj + limitX * scale[0];
    v[8] = *(short *) obj;
    v[1] = *(short *) (obj + 2);
    v[3] = *(short *) (obj + 2) + limitY * scale[1];
    v[5] = *(short *) (obj + 2) + limitY * scale[1];
    v[7] = *(short *) (obj + 2);
    v[9] = *(short *) (obj + 2);
    FUN_003046e0(0xffff00, 0, v, 5, 1.0f, *(float *) (obj + 4));
  }
  return 6;
}
