#include "symbols.h"

extern unsigned char g_4155b0[4][3];
extern unsigned char g_415510[6][22];

/* gfx_setMemberDepthRank 0x12FE90, 352 bytes */
/* permclean: removed the new_var alias, the read through uninitialised p, the empty if and the reuse of p in the second loop (now row and
   pair, as in gfx_initDepthRanks); kept: the do/while with j++ between the two stores (with j++ last the loop is unrolled, 77.7%) */
/* desc: Moves a side member to the given draw depth rank, shifts the ranks in between by one and clears the depth counters. */
void gfx_setMemberDepthRank(unsigned int a, int b)
{
  int i;
  int j;
  unsigned char old;
  unsigned char c;
  unsigned char n;
  unsigned char *p;
  unsigned char *row;
  unsigned char *pair;

  old = g_4155b0[(a & 0xc) >> 2][(a & 0x30) >> 4];
  n = b;
  if (b < 0)
    n = 0;
  for (i = 0; i < 4; i++)
  {
    for (j = 0; j < 3; j++)
    {
      if (old > n)
      {
        p = &g_4155b0[i][j];
        c = *p;
        if (c >= n && c < old)
          *p = c + 1;
        else if (old == c)
          *p = n;
      }
      else if (old < n)
      {
        p = &g_4155b0[i][j];
        c = *p;
        if (c <= n && old < c)
          *p = c - 1;
        else if (old == c)
          *p = n;
      }
    }
  }

  g_415598 = 1;
  for (i = 0, row = g_415510[0]; i < 6; i++, row += 22)
  {
    j = 0;
    pair = row;
    do
    {
      pair[0] = 0;
      j++; /* between the stores: at the end of the body the loop is unrolled */
      pair[1] = 0;
      pair += 2;
    } while (j < 9);
  }
}
