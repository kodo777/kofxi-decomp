#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern int (*g_1dfbe80)(void);
extern int g_1dfbe84;
extern void (*g_1dfbe88)(void);
extern unsigned short g_1dfbe92;

typedef struct { unsigned short timer; unsigned short b; } Tmr345cf0;

/* desc: polls the stored status getter until its value changes and then restores the saved state, aborting the session with the
 * stored reason if the countdown expires first */
void net_awaitStatusChangeLoop(void) {
    volatile Tmr345cf0 *t;
    int s = g_1dfbe84;
    if (s != g_1dfbe80()) {
        FUN_002099d0(g_1dfbe88);
        return;
    }
    t = (volatile Tmr345cf0 *)&g_1dfbe90;
    t->timer--;
    if (t->timer == 0) {
        net_abortSession(g_1dfbe92);
    }
}
