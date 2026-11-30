#include "symbols.h"
extern void FUN_001770d0(void);

typedef struct Ctx176 {
    char pad0[0xc];
    int fc;
    char pad10[0xb4 - 0x10];
    short fb4;
    char padb6[2];
    unsigned fb8;
} Ctx176;

typedef struct Arg176 {
    char pad0[0x10];
    Ctx176 *f10;
} Arg176;

extern unsigned g_9bae00;
extern void result_runScript(Ctx176 *);
extern void result_endMessTask(unsigned);

/* result_messLoop 0x176690, 208 bytes */
/* desc: State entered after the bank load that frees finished resources and runs the demo message script until it ends. */
void result_messLoop(Arg176 *arg)
{
    Ctx176 *c = arg->f10;
    int v;

    if (*(signed char *)&g_9bb578 == 0) {
        v = result_getExitScriptPos();
        if (v != 0) {
            c->fb4 = 1;
            c->fb8 &= ~0x10;
            c->fc = v;
            g_9bb578 = 1;
        }
    }
    FUN_001770d0();
    if (c->fb8 & 1) {
        g_9ba220 = 1;
        *(int *)g_9ba240 = 0;
        task_destroy(arg, 1);
    } else {
        result_runScript(c);
    }
    if (g_9bae00 & 0x80000000) {
        result_endMessTask(0x80000000);
    }
}
