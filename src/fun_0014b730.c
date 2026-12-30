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
/* permclean: removed the new_var[2] aliases (now file and fc itself), the empty statement and the redundant casts of a;
   kept: a & 0xffff (without it the andi 0xffff is gone, 98.2%) and slot, the int copy of second (without it the slot
   is masked again at each use and the s registers move, 97.1%) */
int FUN_0014b730(unsigned short a, int b, unsigned char fc)
{
  int file;
  unsigned char second;
  int slot;

  a = (a & 0xffff) & 0x3f; /* the redundant 16-bit mask forces the target's andi 0xffff */
  if (a >= 48)
  {
    FUN_001284a8(s_3dce00, a);
    a = 48;
  }
  if (fc != 0)
  {
    return 1;
  }
  file = g_35e180[a];
  if (file == 0xffff)
  {
    return 1;
  }
  second = (unsigned char) b >= 3;
  if (g_415d08 == 0)
  {
    snd_startAfsRead(file, g_47b2c0 + second * 0x46000);
    FUN_001284a8(s_3dce20, fc, a, g_392090[a]);
    return 0;
  }
  slot = second; /* the int copy puts the slot in s0 and is masked only once */
  if (snd_pollAfsRead(file, g_47b2c0 + slot * 0x46000) == 0)
  {
    return 0;
  }
  (&g_415d40)[slot] = a;
  FUN_001284a8(s_3dce38);
  return 1;
}
