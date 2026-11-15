/* NON-MATCHING best attempt: best 87.2%: only the first half got the winning shapes (sqrt result reusing w, ternary around whole expr duplicating division, switch cases in order 0..3, !(w==0.0f)); second half still old shape (not applied: dx/dy reused as sin/cos in trig branch is in first half only; sqrt result reuses lim). Remaining diffs: c.eq operand order (target c.eq w,zero; ours zero,w), neg.s fa0 folded into floatToFixed16 arg (target neg into fa0 directly) in first-half trig branch, mula dy/dx order in 2nd half */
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
  float a = ((short) (t >> 16)) + (((float) (t & 0xffff)) / 65536.0f);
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
      if (!(w == 0.0f))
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
      dx = (f & 2) ? (dx) : (-dx);
      *((int *) (p + 0x18)) = floatToFixed16(dx);
      dy = (f & 1) ? (dy) : (-dy);
      *((int *) (p + 0x1c)) = floatToFixed16(dy);
      *((float *) (p + 0x78)) = w;
    }
  }
  if (!(lim < math_wrapDegrees((*((float *) (p + 0x78))) - (*((float *) (p + 0x80))))))
  {
    w = math_wrapDegrees((*((float *) (p + 0x78))) - (*((float *) (p + 0x7c))));
    if (!(lim < w))
    {
      lim = sqrtf((dy * dy) + (dx * dx));
      if (lim == 0.0f)
      {
        *((int *) (p + 0x18)) = 0;
        *((int *) (p + 0x1c)) = 0x10000;
      }
      else
      {
        unsigned f = *((unsigned char *) (p + 0x8c));
        float x;
        float y;
        if (lim <= a)
        {
          a = lim;
        }
        x = (a * (dx / lim)) / 2.0f;
        x = (f & 2) ? (x) : (-x);
        *((int *) (p + 0x18)) = floatToFixed16(x);
        y = (a * (dy / lim)) / 2.0f;
        y = (f & 1) ? (y) : (-y);
        *((int *) (p + 0x1c)) = floatToFixed16(y);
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
        case 2:
          x = -x;
        case 3:
          y = -y;
          break;
        case 1:
          x = -x;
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
