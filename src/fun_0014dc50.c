/* NON-MATCHING best attempt: best 86.7%: scheduling/regalloc differs; target keeps n in a1 via daddiu a1,0,4 (ours folds 4 as const into addiu v0,v0,4) and mask 0xEFFFFFFF built in v0/v1 so t lands in a0 not a2. Tried switch order (reverse source order of cases matches), if-chain, int/uchar/long long/register n */
#include "symbols.h"

int snd_getStageSurfaceType(short *p);

/* snd_resolveSurfaceSeCharaSpecial 0x14DC50, 336 bytes */
/* desc: Builds a group 6 surface sound code, substituting group 3 effects for three particular characters. */
unsigned int snd_resolveSurfaceSeCharaSpecial(unsigned int a0, short **a1)
{
  unsigned char n;
  unsigned char t = snd_getStageSurfaceType(*a1);
  g_35e060 = t;
  g_92ea20 = a0 & 0xEFFFFFFF;
  n = 4;
  if (t != 0)
  {
    t = t - 1;
  }
  switch (t)
  {
    case 2:
      n += (unsigned char) ((t * 5) + 3);
      break;

    case 1:
 do { n += (unsigned char) (t * 5); break; } while (0);

    case 0:
      break;

  }

  switch (*((unsigned short *) (((char *) (*a1)) + 0xEA)))
  {
    case 1:
      a0 = (a0 & (~0xFFF)) | 0x302;
      g_35e060 = 0xFF;
      break;

    case 20:
      a0 = (a0 & (~0xFFF)) | 0x300;
      g_35e060 = 0xFF;
      break;

    case 28:
      a0 = (a0 & (~0xFFF)) | 0x300;
      g_35e060 = 0xFF;
      break;

    default:
      a0 = (a0 & (~0xFFF)) | (n | 0x600);
      break;

  }

  return a0;
}
