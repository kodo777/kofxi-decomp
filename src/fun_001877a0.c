#include "symbols.h"

/* actor_applyRecoverableHealthDelta 0x1877A0, 272 bytes */
/* desc: Applies the pending delta at 0x4b0 to the member's second health value s0a, keeping it at or above health. */
/* permclean: removed the new_var alias and its assignment inside an expression, the negated > test; kept: nothing */
void actor_applyRecoverableHealthDelta(char *p)
{
  short *member;
  char *side;
  unsigned slot;
  unsigned flags;
  short health;
  unsigned activeSlot;
  short delta;
  flags = *((unsigned *) (p + 0xdc));
  slot = (flags & 0x30) >> 4;
  side = ((char *) g_sides) + (((flags & 0xc) >> 2) * 0x248);
  member = (short *) ((side + (slot * 0x20)) + 0x14c);
  activeSlot = *((unsigned char *) (side + 3));
  delta = *((short *) (p + 0x4b0));
  *((short *) (p + 0x4b0)) = 0;
  health = member[4];
  if (health < 0)
  {
    member[5] = -1;
    return;
  }
  if ((*((unsigned char *) (p + 0x4f0))) & 0x80)
  {
    member[5] = health;
    return;
  }
  if (g_1d4d918 & 0x10100)
  {
    member[5] = health;
    return;
  }
  if ((activeSlot == slot) && (delta != 0))
  {
    member[5] += delta;
    health = member[4];
    if (member[5] <= health)
    {
      member[5] = health;
    }
    if (member[5] > 0x70)
    {
      member[5] = 0x70;
    }
    if (member[5] < 0)
    {
      member[5] = -1;
    }
  }
}
