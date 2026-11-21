#include "symbols.h"

/* FUN_00351510 0x351510, 192 bytes */
void FUN_00351510(void)
{
  int i;
  int j;
  int k;
  unsigned char *b0;
  unsigned char *a;
  unsigned char *b;
  k = g_9e9490;
  b0 = (unsigned char *) (&g_sides[k]);
  a = (unsigned char *) (&g_sides[g_9e9488]);
  for (i = 0; i < 3; i++)
  {
    for (j = 0, b = b0; j < 3; j++)
    {
      if (((a[0x150] == b[0x150]) && (a[0x151] < 12)) && (a[0x151] == b[0x151]))
      {
        a[0x151] ^= 1;
        a[0x152] ^= 1;
      }
      b += 0x20;
    }

    a += 0x20;
  }

}
