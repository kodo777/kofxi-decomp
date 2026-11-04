/* NON-MATCHING best attempt: best 91.0%: 3-fn unit (0x300830,0x300850,0x300860); first two match 100%; FUN_00300860 75%: target schedules addiu a2 (fn ptr) before jal with move a1,zero in delay slot, ours has move a1 early and addiu a2 in delay slot. Tried int/void*/long long/uchar/unprototyped a1 type and local fn-ptr temp; no change */
#include "symbols.h"

extern unsigned char g_415cf0;
extern void FUN_001a1380(void);
extern void FUN_002fe1b0(int id, void (*fn)(void), int arg);
extern void FUN_002fe330(int id, unsigned char a, void (*fn)(void));
extern void FUN_00300850(void);
extern void FUN_00300860(void);
extern void FUN_003008a0(void);
extern void FUN_002fdfa0(void (*fn)(void));

void FUN_00300830(void)
{
    FUN_002fe1b0(1000, FUN_00300850, 0);
}

void FUN_00300850(void)
{
    FUN_002fdfa0(FUN_00300860);
}

void FUN_00300860(void)
{
    void (*f)(void);
    if (g_415cf0 == 0) {
        FUN_001a1380();
        f = FUN_003008a0;
        FUN_002fe330(1001, 0, f);
    }
}
