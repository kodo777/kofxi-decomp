#include "symbols.h"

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
extern int FUN_00178560(void);
extern void FUN_001770d0(void);
extern void FUN_0017a650(Ctx176 *);
extern void FUN_0017a590(unsigned);

/* FUN_00176690 0x176690, 208 bytes */
void FUN_00176690(Arg176 *arg)
{
    Ctx176 *c = arg->f10;
    int v;

    if (*(signed char *)&g_9bb578 == 0) {
        v = FUN_00178560();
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
        FUN_00155ca0(arg, 1);
    } else {
        FUN_0017a650(c);
    }
    if (g_9bae00 & 0x80000000) {
        FUN_0017a590(0x80000000);
    }
}
