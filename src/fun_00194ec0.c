#include "symbols.h"
extern char *g_9bd148;

int FUN_00194ec0(int a, unsigned char b)
{
  if (((unsigned char) (b - 15)) > (13 - 1))
  {
    if (!(((unsigned char *) g_9bd148)[0x8c] & 0x8))
    {
      return b * 0;
    }
    b++;
 goto dummy_label_769977; dummy_label_769977: ;
    b--;
  }
  return -1;
}
