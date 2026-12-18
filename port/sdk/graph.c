/* libgraph (Sony SDK 3.1) on the host: exact ports of the functions whose results the game can see (the GParam block at
   0x358410, the draw/display environments it builds in game memory), from the MIPS (addresses as symbols). Hardware access
   (GS CSR, SetGsCrt, the vsync interrupt handler) becomes platform calls. Unconfirmed values are marked CONFIRM: the boot-state
   comparison against PCSX2 decides them (docs/PORT.md). */
#include "ps2rt.h"

typedef unsigned long long u64;
typedef struct { short inter, omode, ffmode, rev; int intc_on, intc_id; } GParam;   /* 0x358410 */
#define GPARAM ((GParam *)0x358410)
#define GS_REV 0x1B   /* CONFIRM: GS CSR revision byte as PCSX2 reports it (read back from the capture's 0x358416) */

GParam *FUN_001003c0(void) { return GPARAM; }   /* sceGsGetGParam */

/* sceGsResetGraph(mode, inter, omode, ffmode): mode 0 = full reset (GS CSR reset, interrupt handler removed), 1 = GS reset only
   (CSR write 0x100, nothing else), 5 = set the mode without resetting; any other mode does nothing. Then SetGsCrt. */
int FUN_00100230(short mode, short inter, short omode, short ffmode)
{
    GParam *g = GPARAM;
    if (mode == 1) return 0;
    if (mode != 0 && mode != 5) return 0;
    g->inter = inter; g->omode = omode; g->ffmode = ffmode != 0; g->rev = GS_REV;
    if (mode == 0 && g->intc_on) { g->intc_id = 0; g->intc_on = 0; }   /* DisableIntc(2), RemoveIntcHandler(2, id) */
    port_gs_crt(inter & 1, omode & 0xFF, ffmode & 1);
    return 0;
}

/* frame buffer size in 2 KB pages (0x100920): width in 64-pixel pages times height in pages of 64 (PSMCT16 family, psm & 2)
   or 32 lines, doubled unless the mode is interlaced with field reads (GParam inter == 1, ffmode == 0) */
static short fb_pages(short psm, short w, short h)
{
    GParam *g = GPARAM;
    int wp = (w + 63 > -1 ? w + 63 : w + 126) >> 6;
    int hp = (psm & 2) ? (h + 63 > -1 ? h + 63 : h + 126) >> 6 : (h + 31 > -1 ? h + 31 : h + 62) >> 5;
    int n = wp * hp;
    u64 key = *(u64 *)g & 0xFFFF0000FFFFull;
    return key == 1 ? (short)n : (short)(n << 1);
}
short FUN_00100920(short psm, short w, short h) { return fb_pages(psm, w, h); }

/* sceGsSetDefDrawEnv(env, psm, w, h, ztest, zpsm) (0x1020A0): FRAME_2, ZBUF_2, XYOFFSET_2, SCISSOR_2, PRMODECONT, COLCLAMP, DTHE,
   TEST_2 as address/data pairs; three data words keep their other bits. Returns 8 (qwords). */
int FUN_001020a0(u64 *env, short psm, short w, short h, short ztest, short zpsm)
{
    env[0] = (u64)(((w >> 6) & 0x3F) << 16) | (u64)(psm & 0xF) << 24;
    env[1] = 0x4D;
    env[3] = 0x4F;
    env[2] = (u64)(long long)fb_pages(psm, w, h) | (u64)(zpsm & 0xF) << 24 | (ztest ? 0 : 1ull << 32);
    env[4] = (u64)((2048 - (short)(w >> 1)) << 4) | (u64)(long long)((2048 - (short)(h >> 1)) << 4) << 32;
    env[5] = 0x19;
    env[6] = (u64)((long long)(w - 1) << 16) | (u64)((long long)(h - 1) << 48);
    env[7] = 0x41;
    env[8] |= 1;  env[9] = 0x1A;
    env[10] |= 1; env[11] = 0x46;
    env[12] = (psm & 2) ? env[12] | 1 : env[12] & ~1ull;
    env[13] = 0x45;
    env[14] = ztest ? (u64)((ztest & 3) << 17) | 0x10000 : 0x30000;
    env[15] = 0x48;
    return 8;
}
