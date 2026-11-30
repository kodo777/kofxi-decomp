#include "symbols.h"

/* com_checkAttackOpDone 0x141280, 192 bytes */
/* desc: Script op completion check for attack inputs that finishes on an actor state flag or after the op timer has expired
 * several times. */
int com_checkAttackOpDone(int unused, int a, char *p)
{
  int f;
  if ((a % 3) == 2)
  {
    f = *((int *) (p + 0x48c));
    if (((f & 0x80000) || (f & 0x100000)) || (f & 0x200000))
    {
      *((int *) (p + 0x214)) = 1;
      *((unsigned char *) (p + 0x260)) = 0;
      return 1;
    }
  }
  if ((*((short *) (p + 0x20c))) == 0)
  {
    unsigned char c;
    *((int *) (p + 0x214)) = 1;
    c = *((unsigned char *) (p + 0x260));
    f = c;
    if (!(f <= (4 - 1)))
    {
      *((int *) (p + 0x214)) = 1;
      *((unsigned char *) (p + 0x260)) = 0;
      return 1;
    }
    *((unsigned char *) (p + 0x260)) = f + 1;
  }
  if ((*((int *) (p + 0x490))) & 0x2000)
  {
    *((int *) (p + 0x214)) = 1;
    *((unsigned char *) (p + 0x260)) = 0;
    return 1;
  }
  return 0;
}
