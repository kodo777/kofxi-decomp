#include "symbols.h"

extern short *side_getPointActorByIndex(int i);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpIfPlayerCrossedX 0x32C610, 224 bytes */
/* desc: Script op that jumps if any of four player objects has the given coordinate between its two stored positions. */
int obj_scriptOpJumpIfPlayerCrossedX(unsigned short *a, char *b)
{
  unsigned short v;
  int cnt;
  int i;
  short y;
  cnt = 0;
  i = 0;
  v = a[0];
  y = a[1];
  do
  {
    short *p = side_getPointActorByIndex(i);
    if (p)
    {
      short lo = p[0];
      int hi = p[5];
      if ((lo < y) && (!(y > ((short) hi))))
      {
        cnt++;
      }
      else
        if ((!(((short) hi) > y)) && (y < lo))
      {
        cnt++;
      }
    }
    i++;
  }
  while (i < 4);
  if (cnt)
  {
    obj_scriptRequest(b, v);
  }
  return 2;
}
