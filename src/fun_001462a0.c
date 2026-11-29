#include "symbols.h"

extern short *side_getPointActor(int obj);
extern void bullet_updateHoming(int obj, int b);

/* bullet_cmdUpdateHomingToActor 0x1462A0, 368 bytes */
/* desc: Script command that sets the homing target to an actor position plus offset and steers toward it. */
int bullet_cmdUpdateHomingToActor(int unused, int obj, int b)
{
  short *p = side_getPointActor(*((int *) (obj + 220)));
  int f = *((unsigned char *) (((char *) p) + 140));
  short x = p[0];
  short y = p[1];
  int nx;
  int ny;
  if (f & 2)
  {
    nx = (short) (x + ((*((short *) (obj + 132))) * (*((float *) (obj + 144)))));
  }
  else
  {
    nx = (short) (x - ((*((short *) (obj + 132))) * (*((float *) (obj + 144)))));
    if ((obj && obj) && obj)
    {
    }
  }
  if (f & 1)
  {
    ny = (short) (y + ((*((short *) (obj + 134))) * (*((float *) (obj + 148)))));
  }
  else
  {
    ny = (short) (y - ((*((short *) (obj + 134))) * (*((float *) (obj + 148)))));
  }
  *((short *) (obj + 136)) = nx;
  *((short *) (obj + 138)) = ny;
  bullet_updateHoming(obj, b);
  return 0;
}
