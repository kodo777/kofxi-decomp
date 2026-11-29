#include "symbols.h"

extern short *FUN_0018a040(int i);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032c610 0x32C610, 224 bytes */
int FUN_0032c610(unsigned short *a, char *b)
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
    short *p = FUN_0018a040(i);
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
