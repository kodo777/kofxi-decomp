#include "symbols.h"
#include "scene.h"
#include "actor.h"

/* bullet_transferToSide 0x1645E0, 352 bytes */
/* desc: moves a slot's two task pointers to another side's table and rewrites the object id */
void bullet_transferToSide(unsigned int a, unsigned short b, unsigned int c)
{
  int n = (unsigned short) bullet_findFreeSlot(c);
  if (n != (-1))
  {
    int sa = (a & 0xc) >> 2;
    int sc = (c & 0xc) >> 2;
    Actor *q;
    unsigned int v;
    g_sides[sc].wc0[n] = g_sides[sa].wc0[b];
    g_sides[sa].wc0[b] = 0;
    g_sides[sc].w100[n] = g_sides[sa].w100[b];
    g_sides[sa].w100[b] = 0;
    q = (Actor *) ((int *) g_sides[sc].w100[n])[4];
    q->slot5e4 = n;
    v = q->id & (~0x3f);
    q->id = v;
    q->id = v | (c & 0x3f);
  }
  else
  {
    n = ((int *) g_sides[(a & 0xc) >> 2].w100[b])[4];
    ((Actor *) n)->slot5e4 = 0xff;
    g_sides[(a & 0xc) >> 2].wc0[b] = 0;
    g_sides[(a & 0xc) >> 2].w100[b] = 0;
  }
}
