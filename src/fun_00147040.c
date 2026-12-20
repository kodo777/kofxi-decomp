#include "symbols.h"
extern void FUN_003046e0(int col, int z, float *v, int n, float a, float b);

extern short *actor_getOwnerActor(char *obj);
extern void actor_requestScriptJump(char *obj, unsigned short a);

/* desc: Script command that jumps when the owner's x lies between the object's x and a point a facing-relative distance away, with
 * a debug draw. */
int bullet_cmdJumpIfOwnerXCrossed(unsigned short *p, char *obj)
{
  unsigned short a = p[0];
  short d = (short) (p[1] * (*((float *) (obj + 0x90))));
  short *new_var;
  short *q = actor_getOwnerActor(obj);
  int new_var2;
  short x;
  new_var = (short *) obj;
  if ((*((unsigned char *) (obj + 0x8c))) & 2)
  {
    x = *((short *) obj);
    d = x + d;
  }
  else
  {
    x = *new_var;
    d = x - d;
  }
  if (d < x)
  {
    if ((d <= (*q)) && (x >= (*q)))
    {
      actor_requestScriptJump(obj, a);
    }
  }
  else
    if ((x <= (*q)) && (d >= (*q)))
  {
    actor_requestScriptJump(obj, a);
  }
  if (g_9ba208 & 0x800)
  {
    float v[10];
    v[0] = *new_var;
    v[2] = *new_var;
    v[8] = *new_var;
    v[4] = d;
    v[6] = d;
    v[1] = g_stage.outTop;
    v[7] = g_stage.outTop;
    v[9] = g_stage.outTop;
    v[3] = g_stage.outBottom;
    v[5] = g_stage.outBottom;
    FUN_003046e0(0xffff00, 0, v, 5, 1.0f, *((float *) (obj + (new_var2 = 4))));
  }
  return 2;
}
