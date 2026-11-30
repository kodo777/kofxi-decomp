#include "symbols.h"
extern char *g_9bd148;

/* desc: Box check handler that rejects kinds 15-27 or when bit 0x04 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag04(int a, unsigned char b)
{
  if (((unsigned char) (b - 15)) > (13 - 1))
  {
    if (!(((unsigned char *) g_9bd148)[0x8c] & 0x4))
    {
      return 0;
    }
  }
  return -1;
}
