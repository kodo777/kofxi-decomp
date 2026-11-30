#include "symbols.h"

typedef struct HitObj {
    unsigned char pad[0x8C]; unsigned char f8c;
    unsigned char pad1[0xDC - 0x8D]; int id;
    unsigned char pad2[0x264 - 0xE0]; unsigned char cnt;
    unsigned char pad3[0x48C - 0x265]; unsigned int f48c;
    unsigned int f490;
    unsigned int f494;
    unsigned int f498;
    unsigned int f49c;
} HitObj;

extern short D_00363EC0[], D_00363EC8[], D_00363ED0[], D_00363ED8[];
extern unsigned short pad_getSlotInput(int a, int b);
extern int actor_isAirJumpBlocked(void *p);
extern void actor_checkHyperJumpInput(void *p);

/* actor_checkAirJump 0x188a00, 736 bytes */
/* desc: State check that starts an extra jump when up is pressed again in the air and the jump count allows it. */
short actor_checkAirJump(HitObj *o)
{
  short r = -1;
  unsigned short k = 0;
  int s;
  int h = actor_getPadSlot(o->id);
  if (!(o->f49c & 0x08000100))
  {
    h = actor_getPadSlot(o->id);
    k = pad_getSlotInput(h, 1);
  }
  if (o->f494 & 1)
  {
    return -1;
  }
  if ((signed char) actor_isAirJumpBlocked(o))
  {
    return -1;
  }
  if (k == 0)
  {
    o->f49c &= 0xFFFBFFFF;
  }
  if (((!(o->f49c & 0x40000)) && (o->cnt < 2)) && (k & 1))
  {
    unsigned char b;
    unsigned char a;
    unsigned int f;
    s = 0;
    a = 0;
    o->f48c &= 0x9FFFFFFF;
    b = 0;
    if (o->f8c & 2)
    {
      a = 1;
    }
    if (pad_getSlotInput(h, 4))
    {
      b = 1;
    }
    if (a ^ b)
    {
      if (k == 5)
      {
        s = 2;
        o->f48c |= 0x40000000;
      }
      else
        if (k == 9)
      {
        s = 1;
        o->f48c |= 0x20000000;
      }
    }
    else
      if (k == 5)
    {
      s = 1;
      o->f48c |= 0x20000000;
    }
    else
      if (k == 9)
    {
      s = 2;
      o->f48c |= 0x40000000;
    }
    o->cnt++;
    o->f49c |= 0x40000;
    actor_checkHyperJumpInput(o);
    f = o->f48c;
    if (f & 0x80)
    {
      r = D_00363EC0[s];
    }
    else
      if (f & 0x100)
    {
      r = D_00363EC8[s];
    }
    else
      if (f & 0x200)
    {
      r = D_00363ED0[s];
      actor_startAfterimage(o, 0, 2, 15, 5, 0);
    }
    else
      if (f & 0x400)
    {
      r = D_00363ED8[s];
      actor_startAfterimage(o, 0, 2, 15, 5, 0);
    }
  }
  return r;
}
