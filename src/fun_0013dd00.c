#include "symbols.h"

extern char *side_getPointActor(int p);
extern char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3);

/* com_isTargetInHeightRange 0x13DD00, 304 bytes */
/* desc: Tests whether the opponent's vertical position lies inside the matchup table's height window for the current situation. */
int com_isTargetInHeightRange(char *o)
{
  char *t;
  int new_var;
  char *p;
  int s;
  int a2;
  int a1;
  int v;
  t = side_getPointActor(*((int *) (o + 0xdc)));
  if (t == 0)
  {
    return 0;
  }
  s = com_getSituationIndex(o);
  a1 = *((unsigned short *) (o + 0xea));
  a2 = *((unsigned char *) (o + 0xf7));
  p = com_getCharRangeList(*((int *) (o + 0xdc)), a1, a2, 0);
  if (p == 0)
  {
    return 0;
    o += 0;
  }
  new_var = 0xea;
  p = (p + ((*((unsigned short *) (t + new_var))) * 0x48)) + (s * 6);
  a2 = (*((unsigned char *) (p + 4))) * 2;
  a1 = (*((unsigned char *) (p + 5))) * 2;
  if ((a2 == 0) && (a1 == 0))
  {
    return 1;
  }
  if (s < 6)
  {
    if (((*((short *) (t + 2))) <= (g_stage.marginBottom - a2)) && ((*((short *) (t + 2))) >= (g_stage.marginBottom - a1)))
    {
      return 1;
    }
  }
  else
    if (((*((short *) (t + 2))) <= ((*((short *) (o + 2))) + a2)) && ((*((short *) (t + 2))) >= ((*((short *) (o + 2))) - a1)))
  {
    return 1;
  }
  return 0;
  return 0;
}
