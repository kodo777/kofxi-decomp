#include "symbols.h"

extern unsigned char snd_getStageSurfaceType(int);

/* snd_resolveSurfaceSeByCode 0x14DAB0, 208 bytes */
/* desc: Builds a group 6 sound code from the requested code's low byte and the stage surface type. */
/* permclean: removed the new_var alias name and its second assignment, 3 * 0 and the casts of the * 5 sums; kept: surface, the byte copy of type (without it the * 5 reads a0 instead of v1, 99.6%), and the cast of type - 1 (without it an andi 0xff is gone, 97.8%) */
unsigned int snd_resolveSurfaceSeByCode(unsigned int arg0, int *arg1)
{
  unsigned char surface;
  unsigned char code;
  int type = snd_getStageSurfaceType(*arg1);

  code = 2;
  switch ((unsigned char) arg0)
  {
    case 6:
      break;

    case 7:
      code += 1;
      break;
  }

  if (type != 0)
  {
    type = (unsigned char) (type - 1); /* the cast forces the andi 0xff after the decrement */
  }
  surface = type; /* the byte copy keeps the switch value and the * 5 in v1 */
  switch (surface)
  {
    case 2:
      code += surface * 5 + 3;
      break;

    case 1:
      code += surface * 5;
      break;

    case 0:
      break;
  }

  return (arg0 & ~0xFFF) | (code | 0x600);
}
