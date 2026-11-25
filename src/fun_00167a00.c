#include "symbols.h"

/* FUN_00167a00 0x167A00, 176 bytes */
int FUN_00167a00(unsigned char *a, unsigned char *b)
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
