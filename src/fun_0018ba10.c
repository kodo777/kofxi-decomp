#include "symbols.h"

/* FUN_0018ba10 0x18BA10, 176 bytes */
int FUN_0018ba10(int arg0, unsigned char *arg1)
{
  int ret = *(arg1++);
  unsigned char i;
  unsigned char j;
  unsigned char found;
  unsigned char new_var;
  unsigned char *p;
  found = 0;
  for (i = 0; i < 3; i++)
  {
    new_var = g_sides[arg0].member[i].m01;
    p = arg1;
    for (j = 0; j < 9; j++)
    {
      if (new_var == (*(p++)))
      {
        found++;
        break;
      }
    }

  }

  if (found < 3)
  {
    ret = 0xFF;
  }
  return ret;
}
