#include "symbols.h"

extern float rand_gameUnitFloat(void);

/* FUN_0014d900 0x14D900, 224 bytes */
#pragma push
#pragma opt_dead_code off
int FUN_0014d900(int a)
{
  unsigned char n = 5.0f * rand_gameUnitFloat();
  unsigned int i = (unsigned char) n;
  if (((int) i) >= 5)
  {
    i = ((unsigned char) (((unsigned char) i) + 3)) * 0;
  }
  switch ((unsigned char) i)
  {
    case 0:

    case 1:

    case 2:
    {
      int t = ((unsigned char) (((unsigned char) i) + 3)) | 0x200;
      a = a & (~0xFFF);
      a = a | t;
    }
      break;

    default:
      a = -1;
      break;

  }

  return a;
}
#pragma pop
