#include "symbols.h"

extern unsigned int g_9bd170;
extern struct { char pad0[0xea]; unsigned short fea; unsigned short fec; char pad1[9]; unsigned char ff7; char pad2[0x398]; unsigned int f490; } *g_9bd188;
extern struct { char pad[0x8c]; unsigned char f8c; } *g_9bd148;
extern unsigned char FUN_00164b90(unsigned short, unsigned char, unsigned short);

/* FUN_00195770 0x195770, 240 bytes */
int FUN_00195770(int a0, unsigned char a1)
{
  unsigned char r = 0;
  if (g_9bd170 & 0xc00)
  {
    return -1;
  }
  if ((unsigned char) (a1 + -15) > (14 - 1))
  {
    if (g_9bd188->f490 & 0x2000)
    {
      return 0;
    }
    if (!(g_9bd148->f8c & 0x80))
    {
      int t = FUN_00164b90(g_9bd188->fea, g_9bd188->ff7, g_9bd188->fec) & 0xff & 0xf0;
      switch (t)
      {
      case 0x30:
      case 0x40:
      case 0x50:
      case 0x60:
        r = 1;
        break;
      }
      if (r)
      {
        return 0;
      }
    }
  }
  return -1;
}
