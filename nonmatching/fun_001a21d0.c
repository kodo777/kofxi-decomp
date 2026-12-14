/* NON-MATCHING best attempt: 2026-12-14 compiler-guided pilot (scripts/explain.py): the 2 missing nops were label alignment (p2alignl, loop blocks of weight >= 8 start 8-aligned at a label): the target's '*s3 = 3' block starts at a label. 'switch (v) { default: *s3 = 3; break; case 4: case 7: ... }' (default FIRST) gives the target length (229 words, diffkind register). Left: one s3/s4 swap: the pointer s3 (n34) and the compiler temp @72 = i & 0xff (n44); @72 is coloured first and takes s3. Moving the s3 declaration (8 positions) does not fix it: try how i & 0xff is formed (int k = i, casts). */
/* NON-MATCHING best attempt: best 98.6%: unchanged. The 2 missing nops are at 0x1a232c (2nd nop after 'beq v,4') and 0x1a233c (after 'b end; sb 3,(s3)', before the v==7||v==4 body); they are NOT in case 1. Tried for the v test: if(v==7||v==4){A}else{*s3=3} (95.8, size 916 but else block placed after A), early '*s3=3; break;' (98.6, same), !(v==7||v==4) (98.6, same), goto A on each value (98.6, same), switch(v){case 7: case 4: A; default} (96.0). Declaring s3 before s7 (98.5). Untried: separate 'int k = i' local for the index and int-arg calls (target passes s5=i to the unsigned-char callees 1a3130/1a2570 and s4=i&0xff elsewhere), i as int with (unsigned char) casts; the nops may be residue (see residue probe) */
#include "symbols.h"

extern int FUN_0011d3f0(int, int);
extern int FUN_0011d818(int, int, int, int);
extern int FUN_0011d950(int, int, int, int);
extern int FUN_0011d5e8(int, int, int, int);
extern int FUN_0011d558(int, int);
extern int FUN_0011dad0(int, int, char *);
extern int FUN_001a2570(unsigned char, int);
extern void FUN_001a3130(unsigned char);
extern void pad_updateVibration(void *);

extern char g_9be8c0[][0xA0];
extern char g_9be960[];
extern unsigned char g_9bea08[][4];
extern unsigned char g_9bea10[][4];
extern unsigned char g_9bea18[][4];
extern unsigned char g_9bea14;
extern unsigned short g_9bea26, g_9bea32;

/* pad_pollAll 0x1A21D0, 928 bytes */
#pragma push
#pragma opt_propagation off
void pad_pollAll(void)
{
    unsigned char i;
    i = 0;
    do {
        register int *s7 = &(&g_9bea38)[i];
        register unsigned char *s3 = g_9bea10[i];
        register unsigned char *s2 = g_9bea18[i];
        register unsigned char *s1 = g_9bea08[i];
        register unsigned char *s6 = g_9bea00[i];
        register char *s8 = g_9be8c0[i];
        register int r;
        int v;
        r = FUN_0011d3f0(i, 0);
        *s7 = r;
        if (r == 0) {
            *s3 = 0;
            *s2 = 0;
            FUN_001a3130(i);
        }
        switch (*s3) {
        case 0:
            if (r == 6 || r == 2) {
                int w = FUN_0011d818(i, 0, 1, 0);
                if (w != 0) {
                    v = FUN_0011d818(i, 0, 2, 0);
                    if (v > 0) w = v;
                    *s1 = w;
                    *s6 = 0;
                    switch (v) {
                    default:
                        *s3 = 3;
                        break;
                    case 4:
                    case 7:
                        if (FUN_0011d818(i, 0, 4, -1) != 0) {
                            if (FUN_0011d950(i, 0, 1, 3) != 1) break;
                            *s1 = 7;
                        }
                        *s3 = 1;
                        break;
                    }
                }
            }
            break;
        case 1:
            if (r == 6 || r == 2) {
                if (FUN_0011d5e8(i, 0, -1, 0) == 0) *s3 = 3;
                if (FUN_0011dad0(i, 0, s8 + 5) != 0) *s3 = 2;
            }
            break;
        case 2:
            if (r == 6 || r == 2) {
                if (FUN_0011d558(i, 0) == 1) *s3 = 1;
                if (FUN_0011d558(i, 0) == 0) {
                    *s3 = 3;
                    *s6 = 1;
                }
            }
            break;
        case 3:
        default:
            if (r == 6 || r == 2) {
                if (FUN_001a2570(i, 0) == 0) {
                    *s3 = 0;
                    *s2 = 0;
                } else {
                    *s2 = 1;
                }
            }
            break;
        }
        i++;
    } while (i < 2);
    if (g_9bea10[0][0] != 3) {
        g_9bea20 = 0;
        g_9bea22 = 0;
        g_9bea24 = 0;
        g_9bea26 = 0;
    }
    if (g_9bea14 != 3) {
        g_9bea2c = 0;
        g_9bea2e = 0;
        g_9bea30 = 0;
        g_9bea32 = 0;
    }
    pad_updateVibration(g_9be8c0);
    pad_updateVibration(g_9be960);
}
#pragma pop
