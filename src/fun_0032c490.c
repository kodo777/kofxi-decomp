#include "symbols.h"

extern short *side_getPointActorByIndex(int i);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032c490 0x32C490, 384 bytes */
static inline unsigned short FUN_0032c490_inline(unsigned short *arg0)
{
  return arg0[1];
}

int FUN_0032c490(unsigned short *p, char *obj)
{
  int i = 0;
  int n = 0;
  unsigned short id = p[0];
  unsigned long flag = FUN_0032c490_inline(p);
  short y0 = p[2];
  short y1 = p[3];
  short x0 = p[4];
  short x1 = p[5];
  unsigned short mode = p[6];
  short ex;
  short ey;
  int e;
  do
  {
    e = (int) side_getPointActorByIndex(i);
    if (e)
    {
      ey = ((short *) e)[1];
      ex = ((short *) e)[0];
      if ((x0 <= ex) && (x1 >= ex))
      {
        if ((y0 <= ey) && (y1 >= ey))
        {
          n++;
        }
      }
      goto dummy_label_325886;
      dummy_label_325886:
      ;

      ;
      ;
    }
    i++;
  }
  while (i < 4);
  if (flag)
  {
    if (mode)
    {
      if (n < 2)
      {
        obj_scriptRequest(obj, id);
      }
    }
    else
      if (n > 0)
    {
      obj_scriptRequest(obj, id);
    }
  }
  else
    if (mode)
  {
    if (n == 0)
    {
      obj_scriptRequest(obj, id);
    }
  }
  else
    if (n >= 2)
  {
    obj_scriptRequest(obj, id);
  }
  return 7;
}
