#include "symbols.h"

extern int g_9bd170;
extern char *g_9bd188;
extern unsigned int FUN_00164b90(unsigned short, unsigned char, unsigned short);

/* FUN_00195950 0x195950, 224 bytes */
int FUN_00195950(int a0, unsigned char a1)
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
    switch ((unsigned char) FUN_00164b90(*(unsigned short *) (p + 0xEA), *(unsigned char *) (p + 0xF7), *(unsigned short *) (p + 0xEC)) & 0xF0)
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
