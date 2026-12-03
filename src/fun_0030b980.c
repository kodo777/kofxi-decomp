#include "symbols.h"

/* stage_applyColorAnim 0x30B980, 208 bytes */
/* desc: Copies the current animation frame's vectors into the object's vector fields at 0xB0, 0xC0 or 0xD0. */
void stage_applyColorAnim(void *unused, char *arg)
{
  unsigned char *p = *((unsigned char **) (arg + 0x10));
  unsigned int i;
  long new_var;
  int *q;
  if (p[0x12F] != 0)
  {
    for (i = 0, q = (int *) p; i < 3; i++, q++)
    {
      unsigned char t;
      if ((t = p[0x12C + i]) != 0)
      {
        float *src;
        new_var = q[0x140 / 4];
        src = ((float (*)[4]) new_var)[*((int *) (arg + 0xB0))];
        if (t == 1)
        {
          sceVu0CopyVector((float *) (p + 0xD0), src);
        }
        else
          if (t == 2)
        {
          sceVu0CopyVector((float *) (p + 0xC0), src);
        }
        else
        {
          sceVu0CopyVector((float *) (p + 0xB0), src);
        }
      }
    }

  }
}
