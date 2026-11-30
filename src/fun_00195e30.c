#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;
extern char *g_9bd188;

/* actor_boxCheckParam4OffNoBit2000OrAttr70 0x195E30, 176 bytes */
/* desc: Box check handler passing kinds outside 15-28, with state bits 0xC00 and attack parameter bit 4 clear, if actor bit 0x2000
 * is clear or the anim attribute has any of bits 0x70. */
int actor_boxCheckParam4OffNoBit2000OrAttr70(int a0, unsigned char a1)
{
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    if (!(g_9bd078 & 4))
    {
      char *p = g_9bd188;
      if (!(*(int *) (p + 0x490) & 0x2000))
      {
        return 0;
      }
      if ((unsigned char) ((unsigned char) actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC)) & 0xF0) & 0x70)
      {
        return 0;
      }
    }
  }
  return -1;
}
