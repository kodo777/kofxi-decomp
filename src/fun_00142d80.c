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
/* permclean: removed the new_var alias, the no-op p + 0, the reuse of the heading and target angle variables for the distance, and the negated conditions; kept: nothing */
int bullet_updateHoming(char *p)
{
  int t = (*((int *) (p + 0x68))) * 2;
  float speed = ((short) (t >> 16)) + (((float) (t & 0xffff)) / 65536.0f);
  float dx = (*((short *) (p + 0x88))) - (*((short *) p));
  float dy = (*((short *) (p + 0x8a))) - (*((short *) (p + 2)));
  float targetAngle = math_vectorAngleDeg(dx, dy);
  float heading;
  float dist;
  if (targetAngle <= math_wrapDegrees((*((float *) (p + 0x78))) + (*((float *) (p + 0x80)))))
  {
    heading = math_wrapDegrees((*((float *) (p + 0x78))) + (*((float *) (p + 0x7c))));
    if (targetAngle <= heading)
    {
      dist = sqrtf((dx * dx) + (dy * dy));
      if (FUN_00142d80_inline() != dist)
      {
        unsigned flags = *((unsigned char *) (p + 0x8c));
        if (dist <= speed)
        {
          speed = dist;
        }
        *((int *) (p + 0x18)) = floatToFixed16((flags & 2) ? ((speed * (dx / dist)) / 2.0f) : (-((speed * (dx / dist)) / 2.0f)));
        *((int *) (p + 0x1c)) = floatToFixed16((flags & 1) ? ((speed * (dy / dist)) / 2.0f) : (-((speed * (dy / dist)) / 2.0f)));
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
      float refAngle = math_referenceAngleDeg(heading);
      int quadrant = math_angleQuadrant(heading);
      int angle = (int) refAngle;
      unsigned flags;
      /* dx/dy now hold the velocity, and the second turn check below reads them */
      dx = speed * FUN_0019f060(angle);
      dy = speed * math_sinAngle16(angle);
      switch (quadrant)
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

      flags = *((unsigned char *) (p + 0x8c));
      *((int *) (p + 0x18)) = floatToFixed16((flags & 2) ? (dx) : (-dx));
      *((int *) (p + 0x1c)) = floatToFixed16((flags & 1) ? (dy) : (-dy));
      *((float *) (p + 0x78)) = heading;
    }
  }
  if (targetAngle >= math_wrapDegrees((*((float *) (p + 0x78))) - (*((float *) (p + 0x80)))))
  {
    heading = math_wrapDegrees((*((float *) (p + 0x78))) - (*((float *) (p + 0x7c))));
    if (targetAngle >= heading)
    {
      dist = sqrtf((dx * dx) + (dy * dy));
      if (FUN_00142d80_inline() != dist)
      {
        unsigned flags = *((unsigned char *) (p + 0x8c));
        if (dist <= speed)
        {
          speed = dist;
        }
        *((int *) (p + 0x18)) = floatToFixed16((flags & 2) ? ((speed * (dx / dist)) / 2.0f) : (-((speed * (dx / dist)) / 2.0f)));
        *((int *) (p + 0x1c)) = floatToFixed16((flags & 1) ? ((speed * (dy / dist)) / 2.0f) : (-((speed * (dy / dist)) / 2.0f)));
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
      float refAngle = math_referenceAngleDeg(heading);
      int quadrant = math_angleQuadrant(heading);
      int angle = (int) refAngle;
      unsigned flags;
      float vx = speed * FUN_0019f060(angle);
      float vy = speed * math_sinAngle16(angle);
      switch (quadrant)
      {
        case 0:
          break;

        case 1:
          vx = -vx;
          break;

        case 2:
          vx = -vx;
          vy = -vy;
          break;

        case 3:
          vy = -vy;
          break;

      }

      flags = *((unsigned char *) (p + 0x8c));
      *((int *) (p + 0x18)) = floatToFixed16((flags & 2) ? (vx) : (-vx));
      *((int *) (p + 0x1c)) = floatToFixed16((flags & 1) ? (vy) : (-vy));
      *((float *) (p + 0x78)) = heading;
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
