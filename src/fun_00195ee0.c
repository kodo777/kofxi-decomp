#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;

/* FUN_00195ee0 0x195EE0, 96 bytes */
int FUN_00195ee0(int a0, unsigned char a1)
{
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    if (!(g_9bd078 & 4))
    {
      return 0;
    }
  }
  return -1;
}
