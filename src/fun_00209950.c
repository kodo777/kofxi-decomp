#include "symbols.h"

extern char s_1c09c10[];
extern char s_1c09c00[];
extern void FUN_00225ef8(int);
extern void FUN_0021ec38(int, int, int, int, int);
extern void FUN_00209870(char *, char *);
extern void FUN_001a47c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_00209830(void);
extern void FUN_002099d0(void *);
extern void FUN_00209a40(void);

/* FUN_00209950 0x209950, 128 bytes */
void FUN_00209950(void)
{
    FUN_00225ef8(0);
    FUN_0021ec38(0, 0x24, 0, 0, 0);
    FUN_00209870(s_1c09c10, s_1c09c00);
    FUN_001a47c0(0);
    task_setOrCreate(FUN_00209830, 1);
    g_1dfbe90 = 4;
    FUN_002099d0(FUN_00209a40);
}
