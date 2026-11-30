#include "symbols.h"

/* fx_fixed88ToFloat 0x1A0580, 144 bytes */
/* desc: Converts an 8.8 fixed-point u16 to a float (high byte + low byte/256). */
float fx_fixed88ToFloat(unsigned short a)
{
  unsigned int lo = a & 0xff;
  float new_var;
  float new_var2;
  unsigned int hi = (a >> 8) & 0xff;
  new_var = (float) lo;
  new_var = new_var / 256.0f;
  return new_var2 = ((float) hi) + new_var;
}
