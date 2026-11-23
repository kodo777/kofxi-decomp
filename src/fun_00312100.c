#include "symbols.h"

/* FUN_00312100 0x312100, 64 bytes */
int FUN_00312100(int a, int b)
{
  int *new_var;
  int *p = *((int * volatile *) (&g_1d50990));
  new_var = p;
  return (~new_var[(b & 0xff) + ((a & 0xff) * (*(&g_1d4d920)))]) != 0;
}
