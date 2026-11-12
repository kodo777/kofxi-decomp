#include "symbols.h"
#include "menuctx.h"
#include "charres.h"

extern char s_3ef798[];
extern char s_3ef7a8[];
extern int g_9eb7e0;
extern int g_9bbdc8;
extern unsigned char g_9bdc9d;
extern char *g_9eb7c8;
extern unsigned char D_3998A0[];
extern unsigned char D_9BF240[];
extern void FUN_0018ec60(int a, int b);
extern void FUN_00203da0(void);
extern void FUN_00203e40(unsigned short a);
extern void FUN_00127120(void *d, void *s, int n);

/* FUN_00203ea0 0x203EA0, 432 bytes */
void FUN_00203ea0(int a)
{
    char buf[256];
    int i;

    if (a > 23) {
        FUN_001297c8(buf, s_3ef798, a);
    } else {
        FUN_001297c8(buf, s_3ef7a8, a);
    }
    g_9bbdc8 = g_9eb7e0;
    g_charSlot[a] = 0;
    FUN_001a3db0(buf, g_9eb7e0);
    FUN_0018ec60(a, 0);
    *(short *)((char *)g_menuCtx + 0x90e) = a;
    *(short *)((char *)g_menuCtx + 0xa98) = 0;
    g_9bdc9d = 0;
    FUN_00203da0();
    *((unsigned char *)g_menuCtx + 0x502) = 0;
    g_menuCtx->f5C = a;
    for (i = 0; i < 16; i++) {
        unsigned short c = *(unsigned short *)(g_9eb7c8 + ((i + (D_3998A0[g_menuCtx->f0] << 4)) << 1));
        if (c != 0xffff) {
            *((unsigned char *)g_menuCtx + (a << 4) + *((unsigned char *)g_menuCtx + 0x502) + 0x524) = i;
            {
                char *p = (char *)g_menuCtx;
                unsigned char n = *(unsigned char *)(p + 0x502);
                *(unsigned char *)(p + 0x502) = n + 1;
                *(unsigned short *)(p + n * 2 + 0x504) = c;
            }
        }
    }
    FUN_00203e40(*(unsigned short *)(g_9eb7c8 + (D_3998A0[g_menuCtx->f0] << 5)));
    FUN_00127120((char *)g_menuCtx + 0x8e, D_9BF240 + (a << 10), 0x400);
}
