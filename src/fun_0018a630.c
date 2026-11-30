#include "symbols.h"
#include "scene.h"

extern int side_countRemainingMembers(int);

/* side_getShiftMember 0x18A630, 368 bytes */
/* desc: Returns the member slot (b29 or b2a, chosen by the second argument) that a side can shift to, or 0xFF if shifting is
 * unavailable. */
int side_getShiftMember(int a0, int a1)
{
  volatile int pad;
  unsigned char *new_var2;
  volatile int pad2;
  int new_var;
  if (g_settings.playStyle != 0)
  {
    return 0xFF;
  }
  new_var = 0xFF;
  if ((g_gameMode == 8) && (g_9e95c0 == 9))
  {
    return new_var;
  }
  if (side_countRemainingMembers(a0) < 2)
  {
    return 0xFF;
  }
  switch ((unsigned char) a1)
  {
    case 1:
    {
      int off = 8 * (73 * (a0 & 0xFF));
      new_var2 = ((unsigned char *) (&g_sides[0].b2a)) + off;
      if (!((*((unsigned char *) (((int **) (((char *) (&g_sides[0].memberPtr[0])) + off))[*new_var2][4] + 0x4f0))) & 0x80))
      {
        return 1;
      }
    }

    case 0:
    {
      int off = (a0 & 0xFF) * 0x248;
      new_var2 = ((unsigned char *) (&g_sides[0].b29)) + off;
      if (!((*((unsigned char *) (((int **) (((char *) (&g_sides[0].memberPtr[0])) + off))[*new_var2][4] + 0x4f0))) & 0x80))
      {
        return 0;
      }
      break;
    }

  }

  return 0xFF;
}
