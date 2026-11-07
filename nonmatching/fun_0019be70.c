/* NON-MATCHING best attempt: best 95.2%: control flow and size match (switch case0 fallthrough case1); only reg alloc differs (target li t0,1 / a3=t / a1,a2 lui bases, ours a3=1 / a2=t). Tried if/else vs switch, 4-arg call with &globals (worse, adds addiu), chained assign */
#include "symbols.h"

extern void FUN_00197ff0(void);
extern int FUN_0019c400(unsigned char i);
extern signed char FUN_0019bf50(int a, int b);
extern signed char g_9bd570;
extern int g_9bd510;

/* FUN_0019be70 0x19BE70, 224 bytes */
void FUN_0019be70(void *arg)
{
    struct { char pad[1]; unsigned char st; unsigned char idx; } *p = *(void **)((char *)arg + 0x10);
    int t;

    switch (p->st) {
    case 0:
        FUN_00197ff0();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        p->st = 1;
    case 1:
        g_9bd570 = FUN_0019bf50(FUN_0019c400(p->idx), 1);
        if (g_9bd570 == 1) {
            t = g_9bd4d8;
            g_9bd514 = g_9bd510 = t;
            g_9bd4f8 = 1;
            g_9bd4d8 = 0;
            FUN_00155ca0(arg);
        }
    }
}
