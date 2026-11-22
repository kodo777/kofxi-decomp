/* NON-MATCHING best attempt: best 99.9%: same size; applying the first-half shapes to the second half (sqrt into lim as dx*dx+dy*dy, !(lim==0.0f) with nonzero branch first, ternary around whole expr in floatToFixed16 arg, switch cases 0..3 in order) and passing (f&2)?dx:-dx straight to floatToFixed16 in first-half trig branch took it 87.2->99.9. Remaining: both c.eq.s have operands swapped (target c.eq w,zero; ours zero,w; writing 0.0f==w changes nothing), and the t=(p+0x68)*2 temp is in a4 instead of t0. Untried: w!=0.0f, a zero float local, moving the t temp's declaration/inlining it, permuter */
#include "symbols.h"

extern float sqrtf(float);
extern int floatToFixed16(float);
extern float FUN_001427d0(float, float);
extern float FUN_001429e0(float);
extern int FUN_00142a70(float);
extern float FUN_0019f060(int);
extern float FUN_0019f0c0(int);
extern float math_wrapDegrees(float);

/* FUN_00142d80 0x142D80, 1280 bytes */
int FUN_00142d80(char *p)
{
  int t = (*((int *) (p + 0x68))) * 2;
  float a =((short) (t >> 16)) + (((float) (t & 0xffff)) / 65536.0f);
  float dx = (*((short *) (p + 0x88))) - (*((short *) (p + 0)));
  float dy = (*((short *) (p + 0x8a))) - (*((short *) (p + 2)));
  float lim = FUN_001427d0(dx, dy);
  float w;
  if (lim <= math_wrapDegrees((*((float *) (p + 0x78))) + (*((float *) (p + 0x80)))))
  {
    w = math_wrapDegrees((*((float *) (p + 0x78))) + (*((float *) (p + 0x7c))));
    if (lim <= w)
    {
      w = sqrtf((dx * dx) + (dy * dy));
      if (!(0.0f == w))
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
      *((float *) (p + 0x78)) = FUN_001427d0(dx, dy);
    }
    else
    {
      float c = FUN_001429e0(w);
      int q = FUN_00142a70(w);
      int i = (int) c;
      unsigned f;
      dx = a * FUN_0019f060(i);
      dy = a * FUN_0019f0c0(i);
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
    w = math_wrapDegrees((*((float *) (p + 0x78))) - (*((float *) (p + 0x7c))));
    if (!(lim < w))
    {
      lim = sqrtf((dx * dx) + (dy * dy));
      if (!(0.0f == lim))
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
      *((float *) (p + 0x78)) = FUN_001427d0(dx, dy);
    }
    else
    {
      float c = FUN_001429e0(w);
      int q = FUN_00142a70(w);
      int i = (int) c;
      unsigned f;
      float x = a * FUN_0019f060(i);
      float y = a * FUN_0019f0c0(i);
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
