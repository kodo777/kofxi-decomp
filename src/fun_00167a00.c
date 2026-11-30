#include "symbols.h"

/* actor_checkCmdFlagMasks 0x167A00, 176 bytes */
/* desc: Command check of the entry's forbidden and required bit masks against the actor's byte at 0x3e9. */
int actor_checkCmdFlagMasks(unsigned char *a, unsigned char *b)
{
  unsigned char new_var;
  register unsigned char x;
  register unsigned char y;
  if ((x = b[30]) != 0)
  {
    if ((*((unsigned short *) (b + 14))) & 0x80)
    {
      if (x == (x & a[1001]))
      {
        return 0;
      }
    }
    else
      if ((new_var = x) & a[1001])
    {
      return 0;
    }
  }
  if ((y = b[31]) != 0)
  {
    if ((*((unsigned short *) (b + 14))) & 0x200)
    {
      if (y != (y & a[1001]))
      {
        return 0;
      }
    }
    else
      if (!(a[1001] & y))
    {
      return 0;
    }
  }
  return 1;
}
