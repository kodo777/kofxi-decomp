#include "symbols.h"

typedef struct {
    short a, b, c;
    unsigned char p, q, r;
    short d, e;
} Rec;

typedef struct {
    short n, max, sum;
    Rec r[16];
} Grp;

extern Grp g_unk9B9E60[];

/* side_pushDamageRecord 0x1761C0, 304 bytes */
/* desc: Appends a hit record to a side's 16-entry history and updates its running sum and maximum count. */
void side_pushDamageRecord(int idx, Rec *s)
{
  Grp *g = &g_unk9B9E60[idx];
  int i;
  int n;
  Grp *new_var;
  Rec *d;
  int new_var2;
  n = g->n;
  if (n >= 16)
  {
    n = 15;
    g->n = 15;
    for (i = 1; i < 16; i++)
    {
      g->r[i - 1].a = g->r[i].a;
      g->r[i - 1].b = g->r[i].b;
      new_var2 = i;
      g->r[i - 1].p = g->r[i].p;
      g->r[i - 1].q = g->r[new_var2].q;
      new_var = g;
      g->r[i - 1].c = new_var->r[new_var2].c;
      g->r[i - 1].r = g->r[i].r;
      g->r[new_var2 - 1].d = g->r[new_var2].d;
      g->r[new_var2 - 1].e = g->r[i].e;
    }

  }
  i = n * 14;
  d = (Rec *) ((i + ((int) g)) + 6);
  d->a = s->a;
  d->b = s->b;
  d->p = s->p;
  d->q = s->q;
  d->c = s->c;
  d->r = s->r;
  d->d = s->d;
  d->e = s->e;
  g->n = g->n + 1;
  if (g->max < s->c)
  {
    g->max = s->c;
  }
  if (s->c < 2)
  {
    g->sum = s->a;
  }
  else
  {
    g->sum = g->sum + s->a;
  }
}
