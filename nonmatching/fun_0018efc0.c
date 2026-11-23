/* NON-MATCHING best attempt: best 98.4%: direct g_charRes[slot].fXX member access (no pointer locals) gives the target's per-field lui/addiu + spilled bases; reads as (unsigned short)member, shifts via (unsigned int) cast for srl, FUN_0019f360 4th arg int 0x40800000 (not float), inner loop for(j<f6e){if(j+i*f6e>=f70)break;}. Only diff: inner break test, target loads f70 (lhu a0) before mult v1,s3,a1 and compares slt at,v1,a0; ours mults first (a0) and loads f70 into v1. Next: swap compare operands (f70 <= j+i*n), temp for f70, or i*n+j order */
#include "symbols.h"

void FUN_0019f350(char *a, char *b, int c, int d, int e);
void FUN_0019f360(char *a, char *b, char *c, int d);

#define F(s, m) ((unsigned short)g_charRes[s].m)

/* FUN_0018efc0 0x18EFC0, 560 bytes */
void FUN_0018efc0(unsigned short id, int *out, char *p5, char *p4, char *p7)
{
    int slot = g_charSlot[id];
    int i, j, k = 0;
    char *src;

    g_charRes[slot].f6e = (unsigned int)F(slot, f6e) >> 4;
    g_charRes[slot].f70 = (unsigned int)F(slot, f70) >> 4;
    g_charRes[slot].f72 = F(slot, f72) << 4;
    g_charRes[slot].f10 <<= 4;
    for (i = 0; i < F(slot, f6c); i++) {
        src = (char *)g_charRes[slot].f00 + ((i * (F(slot, f6e) * 16)) << 5);
        for (j = 0; j < F(slot, f6e); j++) {
            if (j + i * F(slot, f6e) >= F(slot, f70))
                break;
            FUN_0019f350(p4, src, 0x500, g_charRes[slot].f0c, g_charRes[slot].f10);
            FUN_0019f360(p5, p4, p7 + k, 0x40800000);
            p4 += 36;
            p5 += 12;
            src += F(slot, f72);
            k++;
        }
    }
    out[1] = F(slot, f70);
}
