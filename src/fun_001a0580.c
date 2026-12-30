#include "symbols.h"

/* fx_fixed88ToFloat 0x1A0580, 144 bytes */
/* desc: Converts an 8.8 fixed-point u16 to a float (high byte + low byte/256). */
/* permclean: removed the new_var2 assignment in the return, the new_var alias (now frac) and the redundant casts; kept: frac set in two
   steps (as one initializer or inline, the high byte is converted first: 18.5%) */
float fx_fixed88ToFloat(unsigned short a)
{
  unsigned int lo = a & 0xff;
  unsigned int hi = (a >> 8) & 0xff;
  float frac;

  frac = lo;   /* separate from the division: makes the compiler convert the low byte before the high byte */
  frac /= 256.0f;
  return hi + frac;
}
