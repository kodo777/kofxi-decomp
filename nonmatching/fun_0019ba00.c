/* NON-MATCHING best attempt: best 99.8%: only sw zero g_9bd4d8 / sw a2,0xc(s0) swapped in cases 0x41/0x51 (target order i4,f0,iC,sb 4f8,sw 4d8,sb b8 delay). Parked phase 2 tried (all no gain): g->iC=g_9bd4d8 with g->iC as call arg (99.8); i4,f0 before t read (99.8); 4f8=1 next to 4d8=0, before or after iC (97.5: lui 4d8 goes late); opt_common_subs off (much worse). Untried: volatile g_9bd4d8 (declared int in symbols.h, would change every user), b8 position, member types of G500, permuter (register-free store-order swap) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define file_stepLoadMesFile FUN_0019bf50_shared_h
#define gfx_stepUploadMesImage FUN_0019c060_shared_h
#include "symbols.h"
#undef file_stepLoadMesFile
#undef gfx_stepUploadMesImage

extern char s_3deef8[], s_3def00[], s_3def28[], s_3def38[];
extern signed char g_9bd570, g_9bd568;
typedef struct { int f0; int i4; char b8; char pad9[3]; int iC; } G500;
#define P530 ((char *)&g_9bd530)
extern int g_9bd4d8, g_9bd4e0, g_9bd4e8, g_9bd4f0, g_9bd520;
extern unsigned char g_9bd578;
extern signed char g_9bd4f8;
extern signed char file_stepLoadMesFile(char *s, int n);
extern signed char gfx_stepUploadMesImage(char *p, int a, int b, int c);
extern void gfx_bindTextureStub(char *p);
extern void FUN_0019f310(int a, int b);
extern void pool_freeBlockCoalesce(int p);

#define BODY41 \
    int t = g_9bd4d8; \
    g_9bd4d8 = 0; \
    g->iC = t; \
    g->i4 = 1; \
    g->f0 = 0x40800000; \
    g_9bd4f8 = 1; \
    g->b8 = 0; \
    task_destroy(arg, 0x40800000, t, 1);

/* FUN_0019ba00 0x19BA00, 1040 bytes */
void FUN_0019ba00(void *arg)
{
    unsigned char *st = *(unsigned char **)((char *)arg + 16);
    G500 *g = (G500 *)&g_9bd500;
    signed char r;

    switch (st[1]) {
    case 0:
        if (g_settings.b07 == 0)
            st[1] = 0x20;
        else
            st[1] = 0x30;
        break;
    case 0x20:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x21;
    case 0x21:
        r = file_stepLoadMesFile(s_3def28, 0);
        g_9bd570 = r;
        if (r == 1) st[1] = 0x22;
        break;
    case 0x22:
        file_resetLoadStatus();
        g_9bd568 = 0;
        g_9bd4e8 = 0;
        g_9bd4f0 = 0;
        g_9bd578 = 0;
        st[1] = 0x23;
    case 0x23:
        r = gfx_stepUploadMesImage(P530, 6, 16, 0);
        g_9bd568 = r;
        if (r == 1) {
            g_9bd520 = g_9bd4e0;
            g_9bd4e0 = 0;
            gfx_bindTextureStub(P530);
            FUN_0019f310(0, 6);
            st[1] = 0x40;
        }
        break;
    case 0x30:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x31;
    case 0x31:
        r = file_stepLoadMesFile(s_3def38, 0);
        g_9bd570 = r;
        if (r == 1) st[1] = 0x32;
        break;
    case 0x32:
        file_resetLoadStatus();
        g_9bd568 = 0;
        g_9bd4e8 = 0;
        g_9bd4f0 = 0;
        g_9bd578 = 0;
        st[1] = 0x33;
    case 0x33:
        r = gfx_stepUploadMesImage(P530, 6, 16, 0);
        g_9bd568 = r;
        if (r == 1) {
            g_9bd520 = g_9bd4e0;
            g_9bd4e0 = 0;
            pool_freeBlockCoalesce(g_9bd520);
            g_9bd520 = 0;
            gfx_bindTextureStub(P530);
            FUN_0019f310(0, 6);
            st[1] = 0x50;
        }
        break;
    case 0x40:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x41;
    case 0x41:
        r = file_stepLoadMesFile(s_3def00, 1);
        g_9bd570 = r;
        if (r == 1) {
            BODY41
        }
        break;
    case 0x50:
        file_resetLoadStatus();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x51;
    case 0x51:
        r = file_stepLoadMesFile(s_3deef8, 1);
        g_9bd570 = r;
        if (r == 1) {
            BODY41
        }
        break;
    }
}
