#include "symbols.h"

/* result_matchClearTeam 0x18BA10, 176 bytes */
/* desc: Returns the variant byte heading a table row if all three of a side's members appear in the row's nine character ids, else
 * 0xFF. */
int result_matchClearTeam(int arg0, unsigned char *arg1)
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
