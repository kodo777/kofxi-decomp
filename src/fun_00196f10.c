#include "symbols.h"

typedef struct { char pad[0x68]; short h68; short h6a; unsigned char b6c, b6d; } R;
extern short g_9bd118, g_9bd138, g_9bd098, g_9bd0b8;
extern short g_9bd110, g_9bd130, g_9bd090, g_9bd0b0;
extern unsigned char g_9bd0e8, g_9bd078;

/* actor_recordHitPoint 0x196F10, 352 bytes */
/* desc: Computes the midpoint of the overlapping region of the two boxes and stores it in the contact record. */
void actor_recordHitPoint(void)
{
  short t0;
  short a1;
  short t1;
  short a2;
  short x1;
  short y1;
  short x2;
  short y2;
  short x3;
  short y3;
  short x4;
  short y4;
  short m1;
  x1 = g_9bd138 - g_9bd118;
  y1 = g_9bd0b8 - g_9bd098;
  t0 = x1;
  if (x1 < y1)
  {
    t0 = y1;
  }
  x2 = g_9bd138 + g_9bd118;
  y2 = g_9bd0b8 + g_9bd098;
  a1 = x2;
  if (y2 < x2)
  {
    a1 = y2;
  }
  m1 = (t0 + a1) >> 1;
  x3 = g_9bd130 - g_9bd110;
  y3 = g_9bd0b0 - g_9bd090;
  t1 = x3;
  if (x3 < y3)
  {
    t1 = y3;
  }
  x4 = g_9bd130 + g_9bd110;
  y4 = g_9bd0b0 + g_9bd090;
  a2 = x4;
  if (y4 < x4)
  {
    a2 = y4;
  }
  x4 = (t1 + a2) >> 1;
  ((R *) g_9bd0c8)->b6c = g_9bd0e8;
  ((R *) g_9bd0c8)->h68 = m1;
  ((R *) g_9bd0c8)->h6a = x4;
  ((R *) g_9bd0c8)->b6d = g_9bd078;
}
