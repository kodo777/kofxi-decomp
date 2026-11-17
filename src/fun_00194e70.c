#include "symbols.h"

typedef int (*Fn194)(int, int, int);
extern unsigned char D_365BC0[];
extern Fn194 D_365EA0[];
extern char *g_9bd148;

int FUN_00194e70(int a, unsigned char b)
{
  if ((((unsigned char) (b - 15)) > (13 - 1)) && (!(((unsigned char *) g_9bd148)[0x8c] & 0x10)))
  {
    return 0;
  }
  return -1;
}
