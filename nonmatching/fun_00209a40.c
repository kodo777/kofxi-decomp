/* NON-MATCHING best attempt: best 92.1%: target takes the address of g_1dfbe90 once (lui+addiu into a0) then lhu/sh/lhu at 0(a0); ours folds %lo into each access (extra lui, 104 vs 100 bytes). Tried plain, volatile global, volatile ptr local, register volatile ptr, non-volatile ptr. */
#include "symbols.h"

extern char s_3ef830[];
extern char s_1c09c10[];
extern char s_1c09c00[];
extern void FUN_0021f1c8(char *a, char *b, char *c);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00209b70(void);

/* fun_00209a40 0x209A40, 112 bytes */
void FUN_00209a40(void)
{
    register volatile unsigned short *p = &g_1dfbe90;
    *p = *p - 1;
    if (*p == 0) {
        FUN_0021f1c8(s_3ef830, s_1c09c10, s_1c09c00);
        FUN_002099d0(FUN_00209b70);
        FUN_00209b70();
    }
}
