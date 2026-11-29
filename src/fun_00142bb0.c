#include "symbols.h"
extern float sqrtf(float);

static inline float FUN_00142bb0_inline()
{
  return 0.0f;
}

/* desc: Sets the initial velocity and heading angle toward the target point, limited by the speed and axis mode. */
int bullet_initHoming(char *p)
{
  int t = (*((int *) (p + 0x68))) * 2;
  float a = ((short) (t >> 16)) + (((float) (t & 0xffff)) / 65536.0f);
  float dx = (*((short *) (p + 0x88))) - (*((short *) (p + 0)));
  float dy = (*((short *) (p + 0x8a))) - (*((short *) (p + 2)));
  if ((dx == 0.0f) && (dy == 0.0f))
  {
    *((int *) (p + 0x18)) = 0;
    *((int *) (p + 0x1c)) = 0;
  }
  else
  {
    float d = sqrtf((dx * dx) + (dy * dy));
    if (!(FUN_00142bb0_inline() == d))
    {
      unsigned f = *((unsigned char *) (p + 0x8c));
      float x;
      float y;
      if (d <= a)
      {
        a = d;
      }
      a = a / d;
      x = (dx * a) / 2.0f;
      y = (dy * a) / 2.0f;
      x = (f & 2) ? (x) : (-x);
      *((int *) (p + 0x18)) = floatToFixed16(x);
      y = (f & 1) ? (y) : (-y);
      *((int *) (p + 0x1c)) = floatToFixed16(y);
    }
    else
    {
      *((int *) (p + 0x18)) = 0;
      *((int *) (p + 0x1c)) = 0x10000;
    }
  }
  *((float *) (p + 0x78)) = math_vectorAngleDeg(dx, dy);
  *((int *) (p + 0x20)) = 0;
  *((int *) (p + 0x24)) = 0;
  *((char *) (p + 0x30)) = 0;
  *((char *) (p + 0x31)) = 0;
  switch (*((unsigned char *) (p + 0x64)))
  {
    case 0:
      break;

    case 1:
      *((int *) (p + 0x1c)) = 0;
      break;

    case 2:
      *((int *) (p + 0x18)) = 0;
      break;

  }

  return 0;
}
