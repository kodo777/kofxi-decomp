#include "symbols.h"

/* FUN_0019d050 0x19D050, 32 bytes */
static inline int FUN_0019d050_inline(char *arg0)
{
  return (int) arg0;
}

void FUN_0019d050(char *a, unsigned short b)
{
  char *p = (char *) ((b << (3 & 0xFFFFFFFF)) + FUN_0019d050_inline(a));
  *((short *) (p + 256)) = 64;
  *((short *) (((char *) ((b << 3) + ((int) a))) + 260)) = 0;
}
