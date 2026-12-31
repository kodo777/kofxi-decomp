#include "symbols.h"

/* stage_applyColorAnim 0x30B980, 208 bytes */
/* desc: Copies the current animation frame's vectors into the object's vector fields at 0xB0, 0xC0 or 0xD0. */
/* permclean: removed the function-scope new_var alias (now frames, set where it is used); kept: frames as a long (as a pointer, or with no
   variable, the table address and the frame index swap a0/a1, 99.4%) and the assignment inside the if condition (as a separate statement the
   andi 0xff of target is gone, 90.9%) */
void stage_applyColorAnim(void *unused, char *arg)
{
  unsigned char *p = *((unsigned char **) (arg + 0x10));
  unsigned int i;
  int *q;
  if (p[0x12F] != 0)
  {
    for (i = 0, q = (int *) p; i < 3; i++, q++)
    {
      unsigned char target;
      if ((target = p[0x12C + i]) != 0)   /* assigned here: keeps the andi 0xff before the tests below */
      {
        long frames = q[0x140 / 4];   /* long, not a pointer: keeps the table address in a1 and the frame index in a0 */
        float *src = ((float (*)[4]) frames)[*((int *) (arg + 0xB0))];
        if (target == 1)
        {
          sceVu0CopyVector((float *) (p + 0xD0), src);
        }
        else if (target == 2)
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
