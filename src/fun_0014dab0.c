#include "symbols.h"

extern unsigned char FUN_0014d580(int);

/* FUN_0014dab0 0x14DAB0, 208 bytes */
unsigned int FUN_0014dab0(unsigned int arg0, int *arg1)
{
  unsigned char new_var;
  unsigned char a1;
  int a0 = FUN_0014d580(*arg1);
  a1 = 2;
  switch ((unsigned char) arg0)
  {
    case 6:
      break;

    case 7:
      a1 += 1;
      break;

  }

  if (a0 != (3 * 0))
  {
    a0 = (unsigned char) (a0 - 1);
  }
  new_var = (unsigned char) a0;
  switch (new_var)
  {
    case 2:
      new_var = a0;
      a1 += (unsigned char) ((new_var * 5) + 3);
      break;

    case 1:
      a1 += (unsigned char) (new_var * 5);
      break;

    case 0:
      break;

  }

  return (arg0 & (~0xFFF)) | (a1 | 0x600);
}
