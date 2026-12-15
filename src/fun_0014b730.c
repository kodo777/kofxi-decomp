#include "symbols.h"

extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern unsigned short g_35e180[];
extern unsigned int g_392090[];
extern char g_47b2c0[];
extern int g_415d08;
extern int FUN_001284a8(char *, ...);
extern int snd_startAfsRead(int, char *);
extern int snd_pollAfsRead(int, char *);

/* FUN_0014b730 0x14B730, 368 bytes */
int FUN_0014b730(unsigned short a, int b, unsigned char fc)
{
  int new_var[2];
  unsigned char v;
  int c;
  a = (a & 0xffff) & 0x3f;
  if (a >= 48)
  {
    FUN_001284a8(s_3dce00, a);
    a = 48;
  }
  new_var[1] = fc;
  if (new_var[1] != 0)
  {
    return 1;
  }
  ;
  new_var[0] = g_35e180[(unsigned short) a];
  if (new_var[0] == 0xffff)
  {
    return 1;
  }
  v = ((unsigned char) b) >= 3;
  if (g_415d08 == 0)
  {
    snd_startAfsRead(new_var[0], g_47b2c0 + (v * 0x46000));
    FUN_001284a8(s_3dce20, new_var[1], (unsigned short) a, g_392090[(unsigned short) a]);
    return 0;
  }
  c = v;
  if (snd_pollAfsRead(new_var[0], g_47b2c0 + (c * 0x46000)) == 0)
  {
    return 0;
  }
  (&g_415d40)[c] = a;
  FUN_001284a8(s_3dce38);
  return 1;
}
