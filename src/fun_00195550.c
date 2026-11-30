#include "symbols.h"

extern int g_9bd170;
extern char *g_9bd148;
extern char *g_9bd188;

/* actor_boxCheckAttr20Flag80Off 0x195550, 192 bytes */
/* desc: Box check handler passing kinds outside 15-28 when state bits 0xC00, actor bit 0x2000 and box bit 0x80 are clear and the
 * anim attribute class is 0x20. */
int actor_boxCheckAttr20Flag80Off(int a0, unsigned char a1)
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
      if (!(*(unsigned char *) (g_9bd148 + 0x8C) & 0x80))
      {
        unsigned char t = actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC));
        switch (t & 0xF0)
        {
        case 0x20:
          r = 1;
          break;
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
