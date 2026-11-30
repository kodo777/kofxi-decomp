#include "symbols.h"

extern struct { unsigned v : 24; unsigned pad : 8; } D_364120[];

/* side_updateTeamId 0x18B7C0, 592 bytes */
/* desc: Derives a side's team id from its members' team bits, stores it in the side and returns it. */
unsigned char side_updateTeamId(int s)
{
  unsigned char *p;
  long long a;
  unsigned long long v;
  unsigned char idx;
  unsigned char r;
  if (g_settings.playStyle == 0)
  {
    p = (unsigned char *) (((char *) (&g_sides[0].member[0].m01)) + (s * 0x248));
    idx = p[((*((unsigned char *) (((char *) (&g_sides[0].b01)) + (s * 0x248)))) & 0xf) << 5];
  }
  else
  {
    idx = g_sides[s].member[0].m01;
  }
  {
    unsigned char *q = (unsigned char *) (((char *) (&g_sides[0].member[0].m01)) + (s * 0x248));
    a = 0;
    a |= *((int *) (&D_364120[q[0]]));
    a |= *((int *) (&D_364120[q[0x20]]));
    p = &q[0x40];
    a |= *((int *) (&D_364120[*p]));
  }
  if (idx == 33)
  {
    r = 11;
  }
  else
    if (idx == 34)
  {
    r = 12;
  }
  else
    if (idx == 35)
  {
    r = 13;
  }
  else
    if (idx == 36)
  {
    r = 14;
  }
  else
    if (idx == 37)
  {
    r = 15;
  }
  else
    if (idx == 38)
  {
    r = 16;
  }
  else
    if (idx == 39)
  {
    r = 17;
  }
  else
  {
    v = (((unsigned long long) a) << 40) >> 40;
    if (v == 1)
    {
      r = 0;
    }
    else
      if (v == 2)
    {
      r = 1;
    }
    else
      if (v == 4)
    {
      r = 2;
    }
    else
      if (v == 8)
    {
      r = 3;
    }
    else
      if (v == 0x10)
    {
      r = 4;
    }
    else
      if (v == 0x20)
    {
      r = 5;
    }
    else
      if (v == 0x40)
    {
      r = 6;
    }
    else
      if (v == 0x80)
    {
      r = 7;
    }
    else
      if (v == 0x100)
    {
      r = 8;
    }
    else
      if (v == 0x200)
    {
      r = 9;
    }
    else
      if (v == 0x400)
    {
      r = 10;
    }
    else
      if ((a & ((int) 0xff000000)) == ((int) 0xc0000000))
    {
      r = 18;
    }
    else
      if ((a & ((int) 0xff000000)) == 0x40000000)
    {
      r = 19;
    }
    else
      if ((a & ((int) 0xff000000)) == ((int) 0x80000000))
    {
      r = 20;
    }
  }
  g_sides[s].b04 = r;
  return g_sides[s].b04;
}
