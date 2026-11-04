#include "symbols.h"
#include "menuctx.h"

extern void FUN_00204050(void);
extern void FUN_0015ef80(char *p, int v);
extern void FUN_001614a0(char *p, char *q, int v);

/* FUN_00204120 0x204120, 128 bytes */
void FUN_00204120(void)
{
    int t;
    FUN_00204050();
    if (*(int *)((char *)g_menuCtx + 0x30) == 0) {
        FUN_0015ef80((char *)&g_menuCtx->in, 0);
        FUN_001614a0((char *)&g_menuCtx->in, (char *)g_menuCtx + 0xA8C, g_menuCtx->in.f8c);
        t = *(unsigned short *)((char *)g_menuCtx + 0xA9A) & 0xC000;
        if (t) {
            if (t & 0x8000)
                g_menuCtx->fA94 = 8;
        }
    }
}
