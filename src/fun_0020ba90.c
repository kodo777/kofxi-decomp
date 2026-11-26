#include "symbols.h"

typedef struct { unsigned short a[5]; unsigned short flags; } Ent12b;

extern void FUN_0020a6f0(int, int, int, int, int, int, int, int, int, int, int);

static inline void draw1(int x, int y, unsigned short w, unsigned short h, int p2, Ent12b *e, int p3)
{
    FUN_0020a6f0(x, y, w, h, p2, e->a[0], e->a[1], e->a[2], w, h, p3);
}

/* FUN_0020ba90 0x20BA90, 240 bytes */
static inline unsigned short FUN_0020ba90_inline(Ent12b *arg0)
{
  return arg0->a[4];
}

void FUN_0020ba90(int x, int y, int p2, int p3, Ent12b *e)
{
  unsigned int c = p2;
  draw1(x, y, e->a[3], e->a[4], c, e, p3);
  while (e->flags)
  {
    if (e->flags & 1)
    {
      x += e->a[3];
    }
    else
    {
      y += e->a[4];
    }
    e++;
    draw1(x, y, (*e).a[3], FUN_0020ba90_inline(e), c, e, p3);
  }

}
