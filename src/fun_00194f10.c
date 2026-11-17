#include "symbols.h"
extern char *g_9bd148;

int FUN_00194f10(int a, unsigned char b)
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
