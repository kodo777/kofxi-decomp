#include "symbols.h"
#include "port.h"

typedef struct {
    char pad0[0xdc];
    unsigned int dc;        /* 0xDC */
    char pade0[0x12];
    unsigned short f0f2;    /* 0xF2 */
    char padf4[0x172];
    short f266;             /* 0x266 */
    char pad268[0x378];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} S15A8A0;

extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern char g_35ea10[];

/* FUN_0015a8a0 0x15A8A0, 208 bytes */
/* void in the original: fx_runCommand calls it through g_35ea20 and writes through the v0 it leaves, which is
   fx_createEffectTask's result on every path (nothing after the call writes v0); the port returns it */
PORT_TYPE(Task *) FUN_0015a8a0(unsigned char c, Task *o, short *p)
{
    S15A8A0 *s = ((S15A8A0 *)o->work);
    Task *r = fx_createEffectTask(o, 0, fx_scriptSimpleTask, 0, 0, 0);
    if (r) {
        S15A8A0 *t = ((S15A8A0 *)r->work);
        unsigned d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = g_35ea10;
        switch (c - 'A') {
        case 0:
            t->f266 = *p;
            break;
        default:
            t->f266 = 600;
            break;
        }
        t->f0f2 = 0xffff;
        t->f5e0 = 0;
    }
    PORT_RETURN(r)
}

void FUN_0015a960(void)
{
}
