#include "symbols.h"
#include "ee_hw.h"

/* FUN_0020c040 0x20C040, 176 bytes; same shape as FUN_0020d380 */
void FUN_0020c040(void)
{
  __int128 *p;
  p = *((__int128 **) (&g_1c0a490));
  *p = 0;
  *((int *) p) = (g_1c0a498 * 10) + 0x10000000;
  p = *((__int128 **) (&g_1c0a490));
  (p + (g_1c0a498 * 10))[1] = 0;
  *((int *) (&(p + (g_1c0a498 * 10))[1])) = 0x70000000;
  FUN_0010cee0(0);
  FUN_00102810(g_9be688, *((__int128 **) (&g_1c0a490)));
  while (EE_HW_R32(D2_CHCR) & 0x100)
  {
  }

  FUN_0020c0f0();
}
