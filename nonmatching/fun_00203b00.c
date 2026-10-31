/* NON-MATCHING best attempt: best 99.6%: only addu t2,t0,t3 operand order (f65+base vs base+f65) differs; tried regrouping, ptr index, int cast, swapped operand order */
#include "symbols.h"

typedef struct { int f0; char pad[0x61]; unsigned char f65; } S203B00;
extern S203B00 *g_1c09bf8; /* 0x1C09BF8 */
extern unsigned short *g_1c09bf0; /* 0x1C09BF0 */
extern unsigned char D_3998A0[]; /* 0x3998A0 */

/* FUN_00203b00 0x203B00, 160 bytes */
void FUN_00203b00(unsigned int *out, int a, int b)
{
    unsigned int t = D_3998A0[g_1c09bf8->f0];
    unsigned int c = *(unsigned short *)((char *)g_1c09bf0 + ((((a << 8) + (b + ((t * 0xC00) + (*(unsigned char *)((t * 16) + (int)((char *)g_1c09bf8 + g_1c09bf8->f65) + 0x524) << 4))))) << 1));
    *out = 0x80000000;
    *out |= (c & 0x7C00) >> 7;
    *out |= (c & 0x3E0) << 6;
    *out |= (c & 0x1F) << 19;
}
