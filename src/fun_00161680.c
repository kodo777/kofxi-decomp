/* NON-MATCHING best attempt: best 96.7%: `for (i = 0, s = g_sides; ...)` fixed the prologue order (91.2 -> 96.6);
 * pragma opt_dead_assignments off + `unsigned char r` put r&8 in a0; declaring i before s fixed the stack slots (96.7).
 * Left: actor ptr in a1 not v1 (target coalesces pp[30] and actor in v1, so temps go to s4-s6 and lui bases shift by one register).
 * No help: if ((a = pp[30]) != 0) (same), if (pp[30]) a = pp[30][4] (96.5), opt_propagation off (83.7). */
#include "symbols.h"
#include "camera.h"
#include "stage.h"

extern unsigned char stage_getCombinedSideFlags(void);

/* FUN_00161680 0x161680, 608 bytes */
#pragma push
#pragma opt_dead_assignments off
void FUN_00161680(void)
{
  unsigned char *new_var;
  unsigned char *a;
  unsigned char f;
  unsigned int x;
  unsigned int y;
  int j;
  int r;
  int **pp;
  int i;
  Side *s;
  f = 0;
  x = 0;
  y = 0;
  r = stage_getCombinedSideFlags() & 0xff;
  for (i = 0, s = g_sides; i < 4; i++)
  {
    pp = (int **) s;
    for (j = 0; j < ((3 - 1) + 1); j++)
    {
      a = (unsigned char *) pp[30];
      if (a != 0)
      {
        a = (unsigned char *) ((int *) a)[4];
        if ((!(r & 8)) && (!(a[0x8c] & 0x20)))
        {
          if (((*((short *) a)) <= g_cam.marginLeft) ^ 0)
          {
            *((int *) (a + 0x50)) = g_cam.marginLeft - (*((short *) a));
            *((short *) a) = g_cam.marginLeft;
            f |= 1;
            if (g_9b4528 == 0)
            {
              g_9b4528 = *((unsigned int *) (a + 0xdc));
            }
            if (x == 0)
            {
              x = *((unsigned int *) (a + 0xdc));
            }
          }
          else
            if ((*((short *) a)) >= g_cam.marginRight)
          {
            *((int *) (a + 0x50)) = g_cam.marginRight - (*((short *) a));
            *((short *) a) = g_cam.marginRight;
            f |= 2;
            if (g_9b452c == 0)
            {
              g_9b452c = *((unsigned int *) (a + 0xdc));
            }
            if (y == 0)
            {
              y = *((unsigned int *) (a + 0xdc));
            }
          }
          else
          {
            if (g_9b4528 == (*((unsigned int *) (a + 0xdc))))
            {
              g_9b4528 = x;
            }
            if (g_9b452c == ((*((unsigned int *) (a + 0xdc))) ^ 0))
            {
              g_9b452c = y;
            }
          }
        }
        if ((!(a[0x8c] & 0x10)) && (((*((int *) (a + 0x1c))) != 0) || ((*((int *) (a + 0x24))) != 0)))
        {
          if ((*((short *) (a + 2))) >= g_stage.marginBottom)
          {
            new_var = a + 2;
            *((int *) (a + 0x54)) = g_stage.marginBottom - (*((short *) new_var));
            *((short *) new_var) = g_stage.marginBottom;
            if (((!a) && (!a)) && (!a))
            {
            }
          }
        }
      }
      pp++;
    }

    s++;
  }

  if (!(f & 1))
  {
    g_9b4528 = 0;
  }
  if (!(f & 2))
  {
    g_9b452c = 0;
  }
}
#pragma pop
