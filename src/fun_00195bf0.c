#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;
extern char *g_9bd188;

/* actor_boxCheckParam4OffAttrBit20 0x195BF0, 176 bytes */
/* desc: Box check handler passing kinds outside 15-28 when state bits 0xC00, attack parameter bit 4 and actor bit 0x2000 are clear
 * and the anim attribute has bit 0x20. */
int actor_boxCheckParam4OffAttrBit20(int a0, unsigned char a1)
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
        if ((unsigned char) ((unsigned char) actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC)) & 0xF0) & 0x20)
        {
          return 0;
        }
      }
    }
  }
  return -1;
}
