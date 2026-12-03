#include "symbols.h"
extern float FUN_0019f060(int);
extern float sqrtf(float);
extern float math_sinAngle16(int);

/* bullet_updateHoming 0x142D80, 1280 bytes */
static inline float FUN_00142d80_inline()
{
  return 0.0f;
}

/* desc: Steers the velocity toward the target point each frame, limiting how far the heading angle can turn. */
int bullet_updateHoming(char *p)
{
  int t = (*((int *) (p + 0x68))) * 2;
  float *new_var;
  float a = ((short) (t >> 16)) + (((float) (t & 0xffff)) / 65536.0f);
  float dx = (*((short *) (p + 0x88))) - (*((short *) (p + 0)));
  float dy = (*((short *) (p + 0x8a))) - (*((short *) (p + 2)));
  float lim = math_vectorAngleDeg(dx, dy);
  float w;
  if (lim <= math_wrapDegrees((*((float *) (p + 0x78))) + (*((float *) (p + 0x80)))))
  {
    w = math_wrapDegrees((*((float *) (p + 0x78))) + (*((float *) (p + 0x7c))));
    if (lim <= w)
    {
      w = sqrtf((dx * dx) + (dy * dy));
      if (!(FUN_00142d80_inline() == w))
      {
        unsigned f = *((unsigned char *) (p + 0x8c));
        if (w <= a)
        {
          a = w;
        }
        *((int *) (p + 0x18)) = floatToFixed16((f & 2) ? ((a * (dx / w)) / 2.0f) : (-((a * (dx / w)) / 2.0f)));
        *((int *) (p + 0x1c)) = floatToFixed16((f & 1) ? ((a * (dy / w)) / 2.0f) : (-((a * (dy / w)) / 2.0f)));
      }
      else
      {
        *((int *) (p + 0x18)) = 0;
        *((int *) (p + 0x1c)) = 0x10000;
      }
      *((float *) (p + 0x78)) = math_vectorAngleDeg(dx, dy);
    }
    else
    {
      float c = math_referenceAngleDeg(w);
      int q = math_angleQuadrant(w);
      int i = (int) c;
      unsigned f;
      dx = a * FUN_0019f060(i);
      dy = a * math_sinAngle16(i);
      switch (q)
      {
        case 0:
          break;

        case 1:
          dx = -dx;
          break;

        case 2:
          dx = -dx;
          dy = -dy;
          break;

        case 3:
          dy = -dy;
          break;

      }

      f = *((unsigned char *) (p + 0x8c));
      *((int *) (p + 0x18)) = floatToFixed16((f & 2) ? (dx) : (-dx));
      *((int *) (p + 0x1c)) = floatToFixed16((f & 1) ? (dy) : (-dy));
      *((float *) (p + 0x78)) = w;
    }
  }
  if (!(lim < math_wrapDegrees((*((float *) (p + 0x78))) - (*((float *) (p + 0x80))))))
  {
    new_var = (float *) (p + 0x7c);
    w = math_wrapDegrees((*((float *) (p + 0x78))) - (*new_var));
    if (!(lim < w))
    {
      lim = sqrtf((dx * dx) + (dy * dy));
      if (!(FUN_00142d80_inline() == lim))
      {
        unsigned f = *((unsigned char *) (p + 0x8c));
        if (lim <= a)
        {
          a = lim;
        }
        *((int *) (p + 0x18)) = floatToFixed16((f & 2) ? ((a * (dx / lim)) / 2.0f) : (-((a * (dx / lim)) / 2.0f)));
        *((int *) (p + 0x1c)) = floatToFixed16((f & 1) ? ((a * (dy / lim)) / 2.0f) : (-((a * (dy / lim)) / 2.0f)));
      }
      else
      {
        *((int *) (p + 0x18)) = 0;
        *((int *) (p + 0x1c)) = 0x10000;
      }
      *((float *) (p + 0x78)) = math_vectorAngleDeg(dx, dy);
    }
    else
    {
      float c = math_referenceAngleDeg(w);
      int q = math_angleQuadrant(w);
      int i = (int) c;
      unsigned f;
      float x = a * FUN_0019f060(i);
      float y = a * math_sinAngle16(i);
      switch (q)
      {
        case 0:
          break;

        case 1:
          x = -x;
          break;

        case 2:
          x = -x;
          y = -y;
          break;

        case 3:
          y = -y;
          break;

      }

      f = *((unsigned char *) (p + 0x8c));
      x = (f & 2) ? (x) : (-x);
      *((int *) (p + 0x18)) = floatToFixed16(x);
      y = (f & 1) ? (y) : (-y);
      *((int *) (p + 0x1c)) = floatToFixed16(y);
      *((float *) (p + 0x78)) = w;
    }
  }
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
