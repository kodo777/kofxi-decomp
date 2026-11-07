/* NON-MATCHING best attempt: best 95.2%: only difference is delay-slot fill: target beql+daddiu s0,zero,1 vs ours bne/nop/addiu; tried int/long/char/long long flag, cast placement, temp */
#include "symbols.h"

extern int g_9bd170;
extern char *g_9bd148;
extern char *g_9bd188;
extern unsigned int FUN_00164b90(unsigned short, unsigned char, unsigned short);

/* FUN_00195550 0x195550, 192 bytes */
int FUN_00195550(int a0, unsigned char a1)
{
  long long r = 0;
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    char *p = g_9bd188;
    if (!(*(int *) (p + 0x490) & 0x2000))
    {
      if (!(*(unsigned char *) (g_9bd148 + 0x8C) & 0x80))
      {
        unsigned char t = FUN_00164b90(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC));
        if ((t & 0xF0) == 0x20)
        {
          r = 1;
        }
        if (r)
        {
          return 0;
        }
      }
    }
  }
  return -1;
}
