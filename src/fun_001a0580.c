#include "symbols.h"

/* FUN_001a0580 0x1A0580, 144 bytes */
float FUN_001a0580(unsigned short a)
{
  unsigned int lo = a & 0xff;
  float new_var;
  float new_var2;
  unsigned int hi = (a >> 8) & 0xff;
  new_var = (float) lo;
  new_var = new_var / 256.0f;
  return new_var2 = ((float) hi) + new_var;
}
