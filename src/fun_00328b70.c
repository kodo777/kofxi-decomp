#include "symbols.h"
extern void gfx_mesTextTask(void);
extern float director_getSlotDepth(unsigned short a, unsigned short b);
extern char s_4043b0[];
extern volatile unsigned int g_9b4154;
extern volatile unsigned char g_9b4172, g_9b4171;
extern unsigned char g_9b4175;

typedef struct { char pad[0xD4]; unsigned short f; char pad2[4]; unsigned short g; char pad3[2]; unsigned short i; } Arg;

/* director_spriteOpStartScriptTask 0x328B70, 224 bytes */
/* desc: Sprite opcode that clears draw mode bits, creates a positioned task running gfx_mesTextTask and sets a float parameter from
 * the slot table. */
int director_spriteOpStartScriptTask(unsigned short *p, Arg *q)
{
  unsigned short a = p[0];
  short b = ((short *) p)[1];
  short c = ((short *) p)[2];
  short *d;
  unsigned short g;
  q->f = q->f & 0xFE7F;
  d = task_create(gfx_mesTextTask, s_4043b0, 59, 1596, 0)->work;
  d[0] = b;
  d[1] = c;
  if (a != 0)
  {
    g = q->g;
  }
  else
  {
    d[0x13] = result_pickWinQuoteId(g_9b4154, g_9b4172, g_9b4175 ^ 0, g_9b4171);
    g = q->g;
  }
  spriteop_setScriptFloat(director_getSlotDepth(g, q->i));
  return 3;
}
