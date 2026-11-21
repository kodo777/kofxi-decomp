/* NON-MATCHING best attempt: best 95.3%: (was 92.5) b07 is switch(g_settings.b07){case 0: tbl; default: tbl8} (gives target beqz->case0, b->default layout) and tail is one FUN_001a54f0(.., flag ? f3f30(..) : f3db0(..)) ternary: +2.8%. Left: p/var saved regs swapped (target s0=p/size, s1=var; ours s1/s0); target keeps every dead copy of a branch-likely delay-slot instr (addiu a0 at 0x176F2C, move a0,s3 at 0x176F5C, move a0,s2 at 0x177048) plus unfilled nop after 'b default' (0x176EEC) and lone nop at 0x176F3C, ours drops them all; goto found instead of break gave identical code. Try: return-style structure that blocks threading (e.g. found-code in a separate if/else around the rest), splitting the two loops' results into different locals, param p not reused for size; 3 attempts used */
#include "symbols.h"
extern void FUN_001284a8(char *, ...);
extern char g_9bad78[];
extern int g_9ba780, g_9ba7a8;
extern unsigned char g_loadTbl4[];
extern int g_loadTbl8[];
extern int FUN_001a5130(char *, int, int);
extern int FUN_001a5270(char *, int);
extern int FUN_001a3f30(int, int, int);
extern int FUN_001a54f0(char *, int, int);
extern int FUN_001a5710(char *, int);
extern void FUN_00342800(int, int);
extern void FUN_0032d220(void);
extern int FUN_00178470(signed char, signed char);
extern void FUN_0017a530(void *);
extern int FUN_001769f0(unsigned char);
extern int FUN_00176a20(unsigned char);
extern int FUN_0018d6f0(char *, int, int);

/* FUN_00176db0 0x176DB0, 784 bytes */
void FUN_00176db0(char *p)
{
    int id;
    int s2;
    int var;
    unsigned i;

    s2 = 0;
    id = (unsigned char)p[0xbc];
    var = -1;

    if (g_9cb285 != 1 || g_gameMode == 10 || (id != 6 && id != 5 && id != 4 && id != 3)) {
        if (FUN_001769f0(id)) {
            FUN_0017a530(p);
            var = (unsigned char)p[0xbd];
            for (i = 0; i < 107; i++) {
                if (id == g_loadTbl[i].id && var == g_loadTbl[i].var) {
                    s2 = g_loadTbl[i].val;
                    goto found;
                }
            }
        } else {
            for (i = 0; i < 107; i++) {
                if (id == g_loadTbl[i].id) {
                    if (g_loadTbl4[i * 8] == 11) {
                        switch (g_settings.b07) {
                        case 0: s2 = g_loadTbl[i].val; goto found;
                        default: s2 = g_loadTbl8[i * 2]; goto found;
                        }
                    } else {
                        s2 = g_loadTbl[i].val;
                        goto found;
                    }
                }
            }
        }
    found:
        if (s2 == 0) {
            g_9baf68 = 0;
            g_9ba7a8 = 0;
            return;
        }
        FUN_00342800(id, var);
        FUN_0032d220();
        FUN_001284a8(g_3de670);
        p = (char *)((g_sizeTbl[id] + 31) & ~31);
        g_9ba780 = heap_allocFirstFit64((int)p);
        if (g_9ba780 != 0) {
            FUN_001a5130(g_9bad78, g_9ba780, (int)p);
            if (FUN_00176a20(id)) {
                var = FUN_00178470(id, var);
                FUN_00197ff0();
                FUN_0018d6f0(g_3dd858, var, 3);
            }
            var = FUN_001a5270(g_9bad78, (int)p);
            FUN_001a54f0(g_9bad78, var, g_flagTbl[id] ? FUN_001a3f30(s2, var, (int)p) : (int)FUN_001a3db0((void *)s2, var));
            FUN_001a5710(g_9bad78, var);
            FUN_0032c890(0, var);
            g_9baf68 = (char *)FUN_0032c8b0(0, 0);
        }
    }
}
