#include "symbols.h"

extern void net_tickTimeout(void);
extern void FUN_00127120(void *dst, void *src, int n);
extern int FUN_002ed460(void *p, int n);
extern int FUN_002ed2f0(void *p, int n, void *a, unsigned char *b);
extern void FUN_002099d0(void (*fn)(int));
extern void scene_LeaderSelect(int);
extern int g_1dfbe80;
extern int g_1dfbe84;
extern int g_1dfbe88;
extern char D_9BF240[];
extern char D_9E7EE0[];

/* FUN_003516e0 0x3516E0, 608 bytes */
void FUN_003516e0(void)
{
  Side *a;
  int i;
  Side *b;
  Side *b2;
  struct 
  {
    int pad[2];
    int idx[4];
    char buf2[32];
    char buf1[32];
    unsigned char buf3[8];
  } w;
  int *p;
  int n;
  int t;
  int sel;
  int k;
  SideMember *m;
  net_tickTimeout();
  a = &g_sides[g_9e9490];
  b = &g_sides[g_9e9488];
  if (g_1dfbe80 != 0)
  {
    n = 0;
    for (i = 0, b2 = a, p = w.idx; i < 3; i++, b2 = (Side *) (((char *) b2) + (sizeof(SideMember))))
    {
      if (b2->member[0].m05 >= 12)
      {
        p[n++] = i;
      }
    }

    m = (SideMember *) (((char *) a->member) + (w.idx[((unsigned int) g_1dfbe84) >> 4] << 5));
    t = (unsigned char) (m->m05 - 12);
    FUN_00127120(w.buf1, (D_9BF240 + (m->charaId << 10)) + (((t << 8) + ((g_1dfbe84 & 15) << 4)) * 2), 32);
    if (FUN_002ed460(w.buf1, 32) != 0)
    {
      g_1dfbe80 = g_1dfbe80 - 1;
      g_1dfbe84 = g_1dfbe84 + 1;
    }
  }
  if (g_1dfbe88 != 0)
  {
    n = 0;
    for (i = 0, p = w.idx; i < 3; i++)
    {
      if (b->member[i].m05 >= 12)
      {
        p[n++] = i;
      }
    }

    sel = w.idx[((unsigned int) (*((int *) (&g_1dfbe8c)))) >> 4];
    k = (*((int *) (&g_1dfbe8c))) & 15;
    if ((FUN_002ed2f0(w.buf2, 32, w.buf3, &w.buf3[7]) != 0) && (w.buf3[7] != g_9e9490))
    {
      FUN_00127120((D_9E7EE0 + (sel << 10)) + (k << 5), w.buf2, 32);
      g_1dfbe88 = g_1dfbe88 - 1;
      *((int *) (&g_1dfbe8c)) = (*((int *) (&g_1dfbe8c))) + 1;
    }
  }
  if ((g_1dfbe80 == 0) && (g_1dfbe88 == 0))
  {
    FUN_002099d0(scene_LeaderSelect);
  }
}
