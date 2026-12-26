/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1c0a488 g_1c0a488_shared_h
#define g_9be688 g_9be688_shared_h
#define g_1c0a060 g_1c0a060_shared_h
#define g_1c0a068 g_1c0a068_shared_h
#define g_1c0a480 g_1c0a480_shared_h
#define g_1dde818 g_1dde818_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#define FUN_002076c0 FUN_002076c0_shared_h
#define FUN_00207f10 FUN_00207f10_shared_h
#define FUN_0020c180 FUN_0020c180_shared_h
#define gfx_flushUiQuads gfx_flushUiQuads_shared_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1c0a488
#undef g_9be688
#undef g_1c0a060
#undef g_1c0a068
#undef g_1c0a480
#undef g_1dde818
#undef FUN_00102810
#undef FUN_0010cee0
#undef FUN_002076c0
#undef FUN_00207f10
#undef FUN_0020c180
#undef gfx_flushUiQuads

typedef struct {
    signed char q[0x502];
    unsigned char k502;
} G207f10;
extern G207f10 *g_menuCtx;
extern short g_39a368[];
extern short g_39a370[];
extern short g_39a378[];
extern int *g_1c0a488;
extern int g_9be688;
extern int g_9eb7e8;
extern int g_1c0a060;
extern int g_1c0a068;
extern signed char *g_1c0a480;
extern unsigned char g_39a360[][3];
extern unsigned char g_1dde818;
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void FUN_002076c0(void);
void FUN_00207cf0(short *, short *, unsigned char, unsigned char, unsigned char, unsigned char);
void FUN_00207f10(void);
void FUN_0020c180(int);
void FUN_0020c440(int, int);
void gfx_flushUiQuads(void);

/* FUN_00207f10 0x207F10, 496 bytes */
/* desc: Menu frame draw: the two background quads, the optional overlay, then (when queued) the three menu items into the GIF packet at
 * g_1c0a488 closed with an end tag and sent; waits for DMA channel 2 (GIF) before returning. */
void FUN_00207f10(void)
{
    int i;
    short ys[4] = {40, 40, 0, 0};
    ys[3] = (ys[2] = (g_menuCtx->k502 * 16) + 0x3C);
    FUN_00207cf0(g_39a368, g_39a370, 0, 0, 0, 0x40);
    gfx_flushUiQuads();
    if (g_1c0a060 & 1) {
        FUN_0020c180(g_9eb7e8);
    }
    if (g_1dde818) {
        FUN_00207cf0(g_39a378, ys, 0x22, 0x22, 0x22, 0x80);
        FUN_002076c0();
    }
    if (g_1c0a068) {
        for (i = 0; i < 3; i++) {
            FUN_0020c440(i, (*(g_39a360 + g_1dde818))[i]);
        }
        *((__int128 *)g_1c0a488) = 0;
        i = (g_1c0a480 - (signed char *)g_1c0a488) / 16;
        *g_1c0a488 = i + 0x0FFFFFFF;
        *((__int128 *)(((signed char *)g_1c0a488) + (i * 16))) = 0;
        *((int *)((i * 16) + ((signed char *)g_1c0a488))) = 0x70000000;
        FUN_0010cee0(0);
        FUN_00102810(g_9be688, g_1c0a488);
    }
    g_1c0a060 = 0;
    g_1c0a068 = 0;
    g_1c0a480 = ((signed char *)g_1c0a488) + 0x10;
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
