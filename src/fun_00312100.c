#include "symbols.h"

/* pause_hasCommandListPage 0x312100, 64 bytes */
/* desc: Returns whether the command list has data for the given character and page. */
int pause_hasCommandListPage(int a, int b)
{
  int *new_var;
  int *p = *((int * volatile *) (&g_1d50990));
  new_var = p;
  return (~new_var[(b & 0xff) + ((a & 0xff) * (*(&g_1d4d920)))]) != 0;
}
