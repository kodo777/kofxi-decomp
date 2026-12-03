#include "symbols.h"

/* bullet_cmdSetHomingSpeed 0x145BB0, 112 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Script command that on the first frame sets the homing axis mode and speed, zeroes the turn fields and resets the heading
 * to the facing direction. */
int bullet_cmdSetHomingSpeed(unsigned short *a, char *b)
{
  float *new_var;
  if ((*((unsigned char *) (b + 1080))) & 2)
  {
    float z;
    int t;
    t = a[1];
    z = 0.0f;
    *((unsigned char *) (b + 100)) = a[0];
    *((unsigned char *) (101 + b)) = 0;
    *((int *) (b + 104)) = t << 8;
    *((int *) (b + 108)) = 0;
    *((int *) (b + 116)) = 0;
    *((unsigned char *) (b + 112)) = 0;
    *((int *) (b + 124)) = 0;
    *((int *) (b + 128)) = 0;
    *((short *) (b + 132)) = 0;
    *((short *) (b + 134)) = 0;
    if ((*((unsigned char *) (b + 140))) & 2)
    {
      *((float *) (b + 120)) = z;
    }
    else
    {
      new_var = (float *) (b + 120);
      *new_var = 180.0f;
    }
  }
  return 2;
}
#pragma pop
