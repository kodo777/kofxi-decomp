#include "symbols.h"

#define g_1c0a490p (*(__int128 **)&g_1c0a490)
void FUN_0020c0f0(void);

/* FUN_0020d380 0x20D380, 176 bytes */
void FUN_0020d380(void)
{
  __int128 *p;
  p = *((__int128 **) (&g_1c0a490));
  *p = 0;
  *((int *) p) = (g_1c0a080 * 10) + 0x10000000;
  p = *((__int128 **) (&g_1c0a490));
  ;
  (p + (g_1c0a080 * 10))[1] = 0;
  *((int *) (&(p + (g_1c0a080 * 10))[1])) = 0x70000000;
  FUN_0010cee0(0);
  FUN_00102810(g_9be688, *((__int128 **) (&g_1c0a490)));
  while ((*((volatile unsigned int *) 0x1000a000)) & 0x100)
  {
  }

  FUN_0020c0f0();
}
