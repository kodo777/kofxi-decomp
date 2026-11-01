/* NON-MATCHING best attempt: best 74.2%: target loads lbu a1 then lhu a0 directly and fills jal delay slot with move a2,zero; ours hoists a2=0, loads lhu into v0 then moves to a0 (52 vs 48 bytes). Tried locals order, unsigned short proto, K&R proto, ternary. */
#include "symbols.h"

extern unsigned short g_9bd160;
extern unsigned char g_9bd070;
extern int FUN_0018e020(int, int, int);

/* FUN_00197070 0x197070, 48 bytes */
void FUN_00197070(unsigned char *a)
{
    g_9bd070 = FUN_0018e020(a[3] ? g_9bd160 : g_9bd160, a[3], 0);
}
