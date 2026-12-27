/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define obj_clearFlagHandlers obj_clearFlagHandlers_shared_h
#include "symbols.h"
#include "port.h"
#undef obj_clearFlagHandlers

extern int side_getPointActor(int p);
extern int actor_getOwnerActor(int p);
extern void obj_clearFlagHandlers(int p, unsigned int v);

typedef struct {
    unsigned short lo;
    unsigned short hi;
    unsigned short t;
} Arg1491e0;

int FUN_001491e0(Arg1491e0 *a, char *b)
{
  unsigned int lo = a->lo;
  unsigned int hi = a->hi;
  unsigned short t;
  unsigned int v = lo | (hi << 16);
  /* t other than 0 or 1 leaves p unset: p lives in v0, and the op table at 0x35DDB0 is dispatched with jalr v0 (0x141F38),
     so the PS2 uses this function's own address, 0x1491E0, as the object (the same value here). */
  int p PORT_UNINIT(0x1491E0);
  t = a->t;
  if ((*((unsigned char *) (b + 1080))) & 2)
  {
    switch (t)
    {
      case 0:
        p = (int) b;
        break;

      case 1:
        p = side_getPointActor(*((int *) (b + 220)));
        break;

    }

    if ((*((int *) (b + 220))) & 0x1e03c00)
    {
      lo = p;
      obj_clearFlagHandlers(actor_getOwnerActor(lo), v);
    }
    else
    {
      a->hi = a->hi;
      obj_clearFlagHandlers(p, v);
    }
  }
  return 3;
}
