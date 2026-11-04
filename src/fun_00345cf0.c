#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00346c60(int);
extern int (*g_1dfbe80)(void);
extern int g_1dfbe84;
extern void (*g_1dfbe88)(void);
extern unsigned short g_1dfbe92;

typedef struct { unsigned short timer; unsigned short b; } Tmr345cf0;

void FUN_00345cf0(void) {
    volatile Tmr345cf0 *t;
    int s = g_1dfbe84;
    if (s != g_1dfbe80()) {
        FUN_002099d0(g_1dfbe88);
        return;
    }
    t = (volatile Tmr345cf0 *)&g_1dfbe90;
    t->timer--;
    if (t->timer == 0) {
        FUN_00346c60(g_1dfbe92);
    }
}
