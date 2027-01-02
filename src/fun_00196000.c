#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;
extern char *g_9bd148;
extern char *g_9bd188;

/* actor_boxCheckP4OnAttrBit20F80Off_2 0x196000, 192 bytes */
/* desc: identical body to actor_boxCheckParam4OnAttrBit20Flag80Off */
int actor_boxCheckP4OnAttrBit20F80Off_2(int a0, unsigned char a1)
{
  if (g_9bd170 & 0xC00)
  {
    return -1;
  }
  if (((unsigned char) (a1 - 15)) > (14 - 1))
  {
    if (g_9bd078 & 4)
    {
      char *p = g_9bd188;
      if (!(*(int *) (p + 0x490) & 0x2000))
      {
        if (!(*(unsigned char *) (g_9bd148 + 0x8C) & 0x80))
        {
          if ((unsigned char) ((unsigned char) actor_getAnimAttrType(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC)) & 0xF0) & 0x20)
          {
            return 0;
          }
        }
      }
    }
  }
  return -1;
}
