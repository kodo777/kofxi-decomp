#include "symbols.h"

extern short *FUN_0018a010(int obj);
extern void bullet_updateHoming(int obj, int b);

/* FUN_001462a0 0x1462A0, 368 bytes */
int FUN_001462a0(int unused, int obj, int b)
{
  short *p = FUN_0018a010(*((int *) (obj + 220)));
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
