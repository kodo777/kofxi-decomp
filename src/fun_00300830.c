/* this attempt keeps its own declaration of FUN_002fe1b0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_002fe1b0 FUN_002fe1b0_symbols_h
#include "symbols.h"
#undef FUN_002fe1b0

extern unsigned char g_415cf0;
extern void FUN_001a1380(void);
extern void FUN_002fe1b0(int id, void (*fn)(void), int arg);
extern void FUN_002fe330(unsigned short id, void (*a)(void), void (*fn)(void));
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
    if (g_415cf0 != 0) {
        return;
    }
    FUN_001a1380();
    FUN_002fe330(1001, 0, (void (*)(void))(int)FUN_003008a0);
}
