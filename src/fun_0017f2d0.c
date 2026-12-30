#include "symbols.h"

extern float math_fabsf(float x);
extern int actor_getAnimGroup(void *p);
extern signed char g_9b4070[];
typedef struct FadeEnt2 {
    signed char mode;
    char pad[35];
} FadeEnt2;
extern FadeEnt2 g_9b4080[];

typedef struct Ob {
    short x, y;
    char p1[6];
    short xa;
    char p2[2];
    short xe;
    char p3[2];
    short x12;
    char p4[0x28];
    short x3c;
    char p5[0x12];
    int d50;
    char p6[0x43c];
    unsigned int f490;
    char p7[0xa4];
    unsigned int f538;
    char p8[0xa0];
    char *o5dc;
    char p9[0xc];
    short s5ec, s5ee;
} Ob;

typedef struct Pos { short x, y; char pad[0x88]; unsigned char fl; } Pos;
typedef struct P10 { char pad[0x10]; Pos *t; } P10;
typedef struct P1c { char pad[0x1c]; void *p; } P1c;

#define F(p, o, T) (*(T *)((char *)(p) + (o)))

/* actor_resolveContactLinksTask 0x17F2D0, 1120 bytes */
/* desc: Walks the contact link table applying push offsets between linked actors and compacting it, then places attached actors
 * and applies the active screen dim colour. */
void actor_resolveContactLinksTask(void)
{
  int j;
  signed char col = -2;
  int found = 0;
  int i = 0;
  Ob *a;
  Ob *b;
  Ob *last = 0;
  unsigned char n = 0;
  Ent9bb860 *e;
  if (g_9bb858 > 0)
  {
    e = g_9bb860;
    do
    {
      int d;
      b = (Ob *) e->b;
      d = e->d;
      a = (Ob *) e->a;
      if ((((a == 0) || (b == 0)) || (!(d & 0x300))) || (a == last))
      {
        break;
      }
      last = a;
      if (!(d & 0xc00))
      {
        unsigned int k = (b->f538 & 0xf0000) >> 16;
        if (k == 4)
        {
          float x = math_fabsf(a->d50);
          if (x < math_fabsf(b->d50))
          {
            short v = a->x + ((short) (b->d50 - a->d50));
            a->x = v;
            a->xe = v;
            a->x3c = a->x;
            a->x12 = a->x;
            a->xa = a->x;
          }
          else
          {
            float y = math_fabsf(b->d50);
            if (y < math_fabsf(a->d50))
            {
              short v = b->x + ((short) (a->d50 - b->d50));
              b->x = v;
              b->xe = v;
              b->x3c = b->x;
              b->x12 = b->x;
              b->xa = b->x;
            }
          }
          a->d50 = 0;
          b->d50 = 0;
        }
        else
          if (!(a->f490 & 0x2000))
        {
          if ((k == 0) || (actor_getAnimGroup(b) == 2))
          {
            a->x = a->x + ((short) b->d50);
            b->d50 = 0;
          }
        }
      }
      if (!(((unsigned short) e->f) & 0x2040))
      {
        e->f = 0;
      }
      else
      {
        for (j = 0; j < i; j++)
        {
          if (!(!((unsigned short) g_9bb860[j].f)))
          {
            g_9bb860[j].a = e->a;
            g_9bb860[j].b = e->b;
            g_9bb860[j].c = e->c;
            g_9bb860[j].d = e->d;
            g_9bb860[j].e = e->e;
            g_9bb860[j].f = e->f;
            e->f = 0;
            break;
          }
        }

        n = j + 1;
        if (((unsigned short) g_9bb860[j].f) & 0x2000)
        {
          g_9bb860[j].f &= 0xdfff;
          g_9bb860[j].f &= 0xffbf;
        }
      }
      i++;
      e++;
    }
    while (i < g_9bb858);
  }
  for (i = 0; i < g_9b4060; i++)
  {
    Ob *o = (Ob *) g_9b3fe0[i];
    Pos *t = ((P10 *) ((P1c *) o->o5dc)->p)->t;
    if (t->fl & 2)
    {
      o->x = t->x + o->s5ec;
      o->y = t->y - o->s5ee;
    }
    else
    {
      o->x = t->x - o->s5ec;
      o->y = t->y - o->s5ee;
    }
  }

  for (j = 0; j < 4; j++)
  {
    if (g_9b4070[j] > 0)
    {
      col = g_9b4080[j].mode;
      found = 1;
      col = g_9b4080[j].mode;
      break;
    }
  }

  if (found)
  {
    switch (col)
    {
      case 2:
        gfx_setFadeColors(0xffff0000, 0xffff0000, 0xffff0000);
        break;

      case 1:
        gfx_setFadeColors(-1, -1, -1);
        break;

      case 0:
        gfx_setFadeColors(0xff000000, 0xff000000, 0xff000000);
        break;

    }

  }
  g_9b4060 = 0;
  g_9bb858 = n;
}
