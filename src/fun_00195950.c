#include "symbols.h"

extern int g_9bd170;
extern char *g_9bd188;

/* actor_boxCheckNoBit2000OrAttr3To6 0x195950, 224 bytes */
/* desc: Box check handler passing kinds outside 15-28, with state bits 0xC00 clear, if actor bit 0x2000 is clear or the anim
 * attribute class is 0x30-0x60. */
int actor_boxCheckNoBit2000OrAttr3To6(int a0, unsigned char a1)
{
  unsigned char r = 0;
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    char *p = g_9bd188;
    if (!(*(int *) (p + 0x490) & 0x2000))
    {
      return 0;
    }
    switch ((unsigned char) actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC)) & 0xF0)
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
  return -1;
}
