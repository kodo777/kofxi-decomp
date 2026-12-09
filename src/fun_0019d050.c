#include "symbols.h"

/* actor_setEntry100Type40Dur0 0x19D050, 32 bytes */
static inline int FUN_0019d050_inline(char *arg0)
{
  return (int) arg0;
}

/* desc: Writes 0x40 and 0 into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type40Dur0(char *a, unsigned short b)
{
  char *p = (char *) ((b << (3 & 0xFFFFFFFF)) + FUN_0019d050_inline(a));
  *((short *) (p + 256)) = 64;
  *((short *) (((char *) ((b << 3) + ((int) a))) + 260)) = 0;
}
