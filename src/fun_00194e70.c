#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

/* desc: Box check handler that rejects kinds 15-27 or when bit 0x10 of the current box data byte 0x8C is set. */
int actor_boxCheckFlag10(int a, unsigned char b)
{
  if ((((unsigned char) (b - 15)) > (13 - 1)) && (!(((unsigned char *) g_9bd148)[0x8c] & 0x10)))
  {
    return 0;
  }
  return -1;
}
