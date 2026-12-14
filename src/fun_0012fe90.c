#include "symbols.h"

extern unsigned char g_4155b0[4][3];
extern unsigned char g_415510[6][22];

/* FUN_0012fe90 0x12FE90, 352 bytes */
void FUN_0012fe90(unsigned int a, int b)
{
  int i;
  int j;
  int new_var;
  unsigned char old;
  unsigned char c;
  unsigned char n;
  unsigned char *p;
  c = *p;
  new_var = (a & 0x30) >> 4;
  old = g_4155b0[(a & 0xc) >> 2][new_var];
  n = b;
  if (b < 0)
  {
    n = 0;
  }
  for (i = 0; i < 4; i++)
  {
    for (j = 0; j < 3; j++)
    {
      if (old > n)
      {
        p = &g_4155b0[i][j];
        c = *p;
        if ((c >= n) && (c < old))
        {
          *p = c + 1;
        }
        else
          if (old == c)
        {
          *p = n;
          if ((!c) && (!c))
          {
          }
        }
      }
      else
        if (old < n)
      {
        p = &g_4155b0[i][j];
        c = *p;
        if ((c <= n) && (old < c))
        {
          *p = c - 1;
        }
        else
          if (old == c)
        {
          *p = n;
        }
      }
    }

  }

  g_415598 = 1;
  for (i = 0; i < 6; i++)
  {
    j = 0;
    p = g_415510[i];
    do
    {
      p[0] = 0;
      j++;
      p[1] = 0;
      p += 2;
    }
    while (j < 9);
  }

}
