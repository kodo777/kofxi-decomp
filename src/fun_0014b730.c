#include "symbols.h"
/* the original's K&R-style declaration (no prototype), evidenced by call sites with 2 and 3 arguments (snd_pollBankLoad 0x14BB50
   passes a third); the definition's file had a prototype (snd_pollAfsRead passes an unsigned short without zero-extending it) */
extern void snd_startAfsRead();
extern int snd_pollAfsRead();        /* K&R-style too (an int file id passed as is) */

extern char s_3dce00[], s_3dce20[], s_3dce38[];
extern unsigned short g_35e180[];
extern int g_415d08;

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
    debug_printf(s_3dce00, a);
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
    snd_startAfsRead(file, g_47b2c0[second]);
    debug_printf(s_3dce20, fc, a, g_392090[a]);
    return 0;
  }
  slot = second; /* the int copy puts the slot in s0 and is masked only once */
  if (snd_pollAfsRead(file, g_47b2c0[slot]) == 0)
  {
    return 0;
  }
  (&g_415d40)[slot] = a;
  debug_printf(s_3dce38);
  return 1;
}
