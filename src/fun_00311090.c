#include "symbols.h"

extern unsigned char g_9bdaf8;
extern signed char g_9bda08;
extern unsigned short D_3C07B0[];
unsigned short snd_getStageTeamBgmId(void);
void snd_playBgm(int id);

/* scene_GamePlayStartBgm 0x311090, 448 bytes */
/* desc: Picks the music track, from a request or a character's table entry, and starts it depending on the current setting. */
void scene_GamePlayStartBgm(int arg)
{
  int i;
  unsigned short v;
  int s;
  unsigned char t;
  s = 0;
  v = snd_getStageTeamBgmId();
  if (v == 0)
  {
    if ((g_9bdb10 & 3) == 3)
    {
      for (i = 0; i < 4; i++)
      {
        if ((g_sides[i].b0a == 1) && (g_9bdaf8 & (1 << i)))
        {
          s = i;
          break;
        }
      }

    }
    else
    {
      for (i = 0; i < 4; i++)
      {
        if (g_sides[i].b0a != 1)
        {
          s = i;
          break;
        }
      }

    }
    t = side_getCharaId(s);
    switch (t)
    {
      case 0x12:

      case 0x13:

      case 0x14:
        t = side_getCharaFlagIndex(s);
        break;

    }

    if (t > (0x15 - 1))
    {
      t = 0x12;
    }
    v = D_3C07B0[(unsigned char) t];
  }
  if (arg != 0)
  {
    if (g_9bda08 == 7)
    {
      slots_resetGlobals();
      snd_playBgm(((unsigned char) v) | 0x400);
    }
  }
  else
    if (g_9bda08 != 7)
  {
    slots_resetGlobals();
    snd_playBgm(((unsigned char) v) | 0x400);
  }
}
