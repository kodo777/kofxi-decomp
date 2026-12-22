#include "symbols.h"

struct Msg { int pad0; int n; char pad8[8]; char data[1]; };
extern struct Msg g_1dedddc0;
extern void FUN_0034bfa0(int, int, char *);
extern void FUN_002099d0(void *);
extern void FUN_0034ccc0(void);
extern void net_startScreenEnter(void *);

/* FUN_0034cc70 0x34CC70, 80 bytes */
#pragma opt_propagation off
void FUN_0034cc70(void)
{
    struct Msg *p = &g_1dedddc0;
    int n = p->n;
    char *d = p->data;

    FUN_0034bfa0(2, n, d);
    task_setOrCreate(net_drawInfoPanel, 1);
    net_startScreenEnter(FUN_0034ccc0);
}
#pragma opt_propagation reset
