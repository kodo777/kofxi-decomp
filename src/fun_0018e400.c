/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_getPadSlot FUN_00171ab0_shared_h
#define side_getOpponentTeamId FUN_0018a0e0_shared_h
#include "symbols.h"
#undef actor_getPadSlot
#undef side_getOpponentTeamId
extern unsigned short *actor_getCharBattleTable(int a, int b);
extern int actor_getPadSlot(int a);
extern unsigned short pad_getSlotInput(int a, int b);
extern unsigned char side_getOpponentTeamId(int a);
extern char *side_getPointActor(int a);

#pragma push
#pragma opt_dead_code off
unsigned char FUN_0018e400(int a, int b, int c)
{
  unsigned short mask;
  unsigned char flag;
  signed char list[5];
  unsigned short *p;
  int n;
  char *new_var;
  unsigned char r;
  unsigned short w;
  int i;
  mask = pad_getSlotInput(actor_getPadSlot(b), 1);
  mask = mask & 0xf00;
  switch (a & 0xff)
  {
    case 0:
      p = actor_getCharBattleTable(c & 0xff, 7);
      flag = 0;
      break;

    case 1:
      p = actor_getCharBattleTable(c & 0xff, 8);
      flag = 0;
      break;

    case 2:
      p = actor_getCharBattleTable(c & 0xff, 9);
      flag = 1;
      break;

    case 3:
      p = actor_getCharBattleTable(c & 0xff, 10);
      flag = 0;
      break;

  }

  if (p)
  {
    n = *(p++);
    i = 0;
    if (n > 0)
    {
      int bf = b & 0x200;
      do
      {
        unsigned char ok;
        w = *(p++);
        ok = 0;
        if ((!(w & 0x8000)) || bf)
        {
          switch ((w >> 6) & 3)
          {
            case 0:
              ok = 1;
              break;

            case 1:
            {
              unsigned char t = side_getOpponentTeamId(b);
              if ((w & 0x3f) == t)
              {
                ok = 1;
              }
            }
              break;

            case 2:
              new_var = side_getPointActor(b);
            {
              unsigned short t = *((unsigned short *) (new_var + 0xea));
              if ((w & 0x3f) == t)
              {
                ok = 1;
              }
            }
              break;

            case 3:
              ok = 1;
              break;

          }

          if (ok)
          {
            break;
          }
        }
      }
      while ((++i) < n);
    }
    if (n <= i)
    {
      return 0;
    }
    if (!flag)
    {
      mask = 0;
    }
    if (mask)
    {
      for (i = 0; i < 4; i++)
      {
        int bit = 0x100 << i;
        if (mask & bit)
        {
          r = i;
          mask &= (unsigned short) bit;
        }
      }

      if (!(w & mask))
      {
        r = 0;
      }
    }
    else
    {
      unsigned char cnt = 0;
      for (i = 0; i < 5; i++)
      {
        list[i] = -1;
        if (w & (0x100 << i))
        {
          list[cnt++] = i;
        }
      }

      r = list[(unsigned char) (cnt * rand_unitFloat())];
    }
  }
  else
  {
    r = 0;
  }
  return r;
}
#pragma pop
