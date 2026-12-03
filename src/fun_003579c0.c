#include "symbols.h"
#include "challenge.h"

extern unsigned char *side_getPointActorByIndex();
extern void obj_dispatchFlagHandlers();

typedef struct {
    char pad[0x15a];
    short s15a;
} SideX;

/* challenge_judgeWinFoeBoostOwnS15a 0x3579C0, 288 bytes */
/* desc: Challenge handler that boosts the opponent's flags and gauges and sets the player's halfword 0x15A to -1. */
int challenge_judgeWinFoeBoostOwnS15a(void)
{
  int *new_var;
  int s = *((unsigned char *) (&g_challenge.step));
  switch (s)
  {
    case 0:
      new_var = (int *) (&g_challenge.w1c);
      g_challenge.b45 = 7;
      g_challenge.b46 = 7;
      *new_var = 2;
      *((unsigned char *) (&g_challenge.step)) = s + 1;
      break;

    case 1:
      if (!(g_sceneId == 0x303))
    {
      return;
    }
    else
    {
      unsigned char *o = side_getPointActorByIndex(g_9e9720 ^ 1);
      if (o[0xf7] == 0)
      {
        obj_dispatchFlagHandlers(o, 0x5000000);
      }
      *((int *) (((char *) (&g_sides[0].i38)) + ((g_9e9720 ^ 1) * 0x248))) = 0x230;
      *((int *) (((char *) (&g_sides[0].i3c)) + ((g_9e9720 ^ 1) * 0x248))) = 0xE0;
      s = 0x248;
      *((short *) (((char *) (&((SideX *) g_sides)->s15a)) + (g_9e9720 * s))) = -1;
    }
      break;

  }

  challenge_checkMatchResult();
}
