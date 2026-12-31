#include "symbols.h"

/* actor_checkCmdFlagMasks 0x167A00, 176 bytes */
/* desc: Command check of the entry's forbidden and required bit masks against the actor's byte at 0x3e9. */
/* permclean: removed the new_var alias and register on both masks; kept: the assignments inside the two if conditions (as separate
   statements the andi 0xff of each mask before its tests is gone, 88.6%) */
int actor_checkCmdFlagMasks(unsigned char *a, unsigned char *b)
{
  unsigned char forbidden;
  unsigned char required;

  /* assigning inside the condition keeps the andi 0xff at each use of the mask (here and for required) */
  if ((forbidden = b[30]) != 0)
  {
    if (*(unsigned short *)(b + 14) & 0x80)
    {
      if (forbidden == (forbidden & a[1001]))
        return 0;
    }
    else if (a[1001] & forbidden)
      return 0;
  }
  if ((required = b[31]) != 0)
  {
    if (*(unsigned short *)(b + 14) & 0x200)
    {
      if (required != (required & a[1001]))
        return 0;
    }
    else if (!(a[1001] & required))
      return 0;
  }
  return 1;
}
