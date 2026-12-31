#include "symbols.h"

/* bullet_cmdSetHomingSpeed 0x145BB0, 112 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Script command that on the first frame sets the homing axis mode and speed, zeroes the turn fields and resets the heading
 * to the facing direction. */
/* permclean: removed the new_var alias and the swapped operands of b + 101, named speed and zero; kept: zero (the constant
 * 0.0f is stored from the integer zero register, 89.1%) and speed (read in place, a[1] is loaded after a[0] is stored, 85.5%) */
int bullet_cmdSetHomingSpeed(unsigned short *a, char *b)
{
  if ((*((unsigned char *) (b + 1080))) & 2)
  {
    float zero;
    int speed;
    speed = a[1]; /* read before the mode in a[0] is stored */
    zero = 0.0f;  /* a variable keeps 0.0f in a float register; the constant is stored as the integer zero */
    *((unsigned char *) (b + 100)) = a[0];
    *((unsigned char *) (b + 101)) = 0;
    *((int *) (b + 104)) = speed << 8;
    *((int *) (b + 108)) = 0;
    *((int *) (b + 116)) = 0;
    *((unsigned char *) (b + 112)) = 0;
    *((int *) (b + 124)) = 0;
    *((int *) (b + 128)) = 0;
    *((short *) (b + 132)) = 0;
    *((short *) (b + 134)) = 0;
    if ((*((unsigned char *) (b + 140))) & 2)
    {
      *((float *) (b + 120)) = zero;
    }
    else
    {
      *((float *) (b + 120)) = 180.0f;
    }
  }
  return 2;
}
#pragma pop
