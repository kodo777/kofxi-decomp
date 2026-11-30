#include "symbols.h"

extern unsigned int g_9bd170;
extern struct { char pad0[0xea]; unsigned short fea; unsigned short fec; char pad1[9]; unsigned char ff7; char pad2[0x398]; unsigned int f490; } *g_9bd188;
extern struct { char pad[0x8c]; unsigned char f8c; } *g_9bd148;

/* actor_boxCheckAttr3To6Flag80On 0x195860, 240 bytes */
/* desc: Box check handler passing kinds outside 15-28 when state bits 0xC00 and actor bit 0x2000 are clear, box bit 0x80 is set
 * and the anim attribute class is 0x30-0x60. */
int actor_boxCheckAttr3To6Flag80On(int a0, unsigned char a1)
{
  unsigned char r = 0;
  if (g_9bd170 & 0xc00)
  {
    return -1;
  }
  if ((unsigned char) (a1 + -15) > (14 - 1))
  {
    if (!(g_9bd188->f490 & 0x2000) && (g_9bd148->f8c & 0x80))
    {
      int t = actor_getAnimAttrType(g_9bd188->fea, g_9bd188->ff7, g_9bd188->fec) & 0xff & 0xf0;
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
