#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;

/* actor_boxCheckParam4On 0x1963B0, 96 bytes */
/* desc: Box check handler that passes kinds outside 15-28 when attack parameter bit 4 is set and state bits 0xC00 are clear. */
int actor_boxCheckParam4On(int a0, unsigned char a1)
{
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    if (g_9bd078 & 4)
    {
      return 0;
    }
  }
  return -1;
}
