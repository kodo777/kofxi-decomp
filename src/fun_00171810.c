/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define pad_slotAccessStub FUN_001717c0_shared_h
#define side_clearStatSlot FUN_00171ad0_shared_h
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots
#undef pad_slotAccessStub
#undef side_clearStatSlot

typedef struct SlotPair {
    unsigned short x;
    unsigned short y;
} SlotPair;

typedef struct Slot {
    unsigned short pad[13];
    unsigned short f1a;
    SlotPair tab[64];
    unsigned short f11c;
    SlotPair tab2[64];
    unsigned short f21e;
    unsigned short pad220[2];
    unsigned short f224[4];
    unsigned short pad22c;
} Slot;

extern Slot g_padSlots[];
extern void pad_slotAccessStub(int);
extern void side_clearStatSlot(int);

/* pad_resetSlot 0x171810, 672 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
/* desc: Clears an input slot completely, or only the part chosen by mode: current input, either history ring or the buffered
 * count. */
void pad_resetSlot(int a, int mode)
{
  Slot *s = &g_padSlots[a];
  SlotPair *p3;
  SlotPair *p2 = s->tab;
  unsigned short *r;
  int i;
  unsigned short x;
  unsigned short y;
  p3 = s->tab2;
  r = s->f224;
  pad_slotAccessStub(a);
  switch (mode)
  {
    case 1:
      side_clearStatSlot(a);
      break;

    case 2:
      x = s->tab[s->f1a].x;
      y = s->tab[s->f1a].y;
    {
      SlotPair *q = s->tab;
      for (i = 0; i < 64; i++)
      {
        q->x = 0;
        q->y = 0;
        q++;
      }

    }
      s->f1a = 1;
      s->tab[0].x = 0x8000;
      s->tab[0].y = 0xffff;
      s->tab[1].x = x;
      s->tab[1].y = y;
      break;

    case 3:
      s->f21e = 0;
      s->f11c = 0;
      for (i = 0; i < 64; i++)
    {
      p3->x = 0;
      p3->y = 0;
      p3++;
    }

      break;

    case 4:
      s->f21e = 0;
      break;

    case -1:
      break;

    default:
      side_clearStatSlot(a);
      s->f1a = 0;
      for (i = 0; i < 64; i++)
    {
      p2->x = 0;
      p2->y = 0;
      p2++;
    }

      s->f11c = 0;
      for (i = 0; i < 64; i++)
    {
      p3->x = 0;
      p3->y = 0;
      p3++;
    }

      s->f21e = 0;
      r[0] = 0x100;
      r[1] = 0x200;
      r[2] = 0x400;
      r[3] = 0x800;
      break;

  }

}
#pragma pop
