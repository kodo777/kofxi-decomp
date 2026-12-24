/* libgraph (Sony SDK 3.1) on the host: exact ports of the functions whose results the game can see (the GParam block at
   0x358410, the draw/display environments it builds in game memory), from the MIPS (addresses as symbols). Hardware access
   (GS CSR, SetGsCrt, the vsync interrupt handler) becomes platform calls. Unconfirmed values are marked CONFIRM: the boot-state
   comparison against PCSX2 decides them (docs/PORT.md). */
#include "ps2rt.h"
#include "../gs/gs.h"
#include <stdlib.h>
#include <string.h>

typedef unsigned long long u64;
typedef struct { short inter, omode, ffmode, rev; int (*vsync_cb)(int); int intc_id; } GParam;   /* 0x358410 */
#define GPARAM ((GParam *)0x358410)
#define GS_REV 0x1B   /* GS CSR revision byte: 0x358416 in the PCSX2 main-menu snapshot (build/mipsdiff/base.bin, 2026-12-19) */

GParam *FUN_001003c0(void) { return GPARAM; }   /* sceGsGetGParam */

/* sceGsResetGraph(mode, inter, omode, ffmode): mode 0 = full reset (GS CSR reset, interrupt handler removed), 1 = GS reset only
   (CSR write 0x100, nothing else), 5 = set the mode without resetting; any other mode does nothing. Then SetGsCrt. */
int FUN_00100230(short mode, short inter, short omode, short ffmode)
{
    GParam *g = GPARAM;
    if (mode == 1) return 0;
    if (mode != 0 && mode != 5) return 0;
    g->inter = inter; g->omode = omode; g->ffmode = ffmode != 0; g->rev = GS_REV;
    if (mode == 0 && g->vsync_cb) { g->intc_id = 0; g->vsync_cb = 0; }   /* DisableIntc(2), RemoveIntcHandler(2, id) */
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
int FUN_00100920(short psm, short w, short h) { return fb_pages(psm, w, h); }   /* int: recompiled callers read the whole register */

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

/* sceGsSyncVCallback(f) (0x102000): installs f as the VBLANK-start interrupt handler (GParam +8, the handler id at +12; 0
   removes it); returns the old one. The game passes host functions: the stored word is a host code pointer, which the
   boot-state comparison translates back to its MIPS address (docs/PORT.md). */
#define INTC_ID 6   /* the AddIntcHandler id PCSX2's kernel handed out: 0x35841C in the main-menu snapshot (2026-12-19) */
void *FUN_00102000(int (*f)(int))
{
    GParam *g = GPARAM; void *old = (void *)g->vsync_cb;
    if (!f) { g->vsync_cb = 0; g->intc_id = 0; return old; }
    g->vsync_cb = f; g->intc_id = INTC_ID;
    return old;
}

/* sceGsSyncV(mode) (0x1010B8): waits for the next vsync; returns the field (CSR FIELD bit) in interlaced mode. No caller reads
   the result. One call is one frame of the port (port_frame: the vsync callback runs inside, --frames stops there). */
int FUN_001010b8(int mode)
{
    (void)mode;
    port_frame();
    return GPARAM->inter == 1 ? (int)(port_frames & 1) : 0;
}
void port_vsync_callback(void) { GParam *g = GPARAM; if (g->vsync_cb) g->vsync_cb(2); }

/* sceGsSyncPath(mode, timeout) (0x101150): waits for DMA channels 1/2 and the GIF to go idle; on a timeout prints the channel
   registers and returns -1. The port's paths are always idle: 0. */
int FUN_00101150(int mode, int timeout) { (void)mode; (void)timeout; return 0; }

/* (0x102BE8): sets FBRST bit 1 (VU0 reset; libdev's sceDevVu0Reset, CONFIRM the name). No VU0 in the port. */
void FUN_00102be8(void) {}

/* (0x100438, sceGsSetDefDispEnv for the DTV modes): reads the ROM version file (string at 0x3D9980) and returns whether the
   ROM date is after 2001-06-08. Only progressive/DTV output reaches it: not supported before the progressive mode is (M1). */
int FUN_00100438(void) { port_log("TRAP: the ROM version check (DTV/progressive output) is not ported yet"); port_report(); exit(3); }
/* (0x1004D8): kernel syscall 128 (the GS H-sync parameters the DTV modes need); same path as 0x100438. */
int FUN_001004d8(void) { port_log("TRAP: syscall 128 (DTV/progressive output) is not ported yet"); port_report(); exit(3); }

/* sceGsPutDispEnv(disp) (0x100860): writes PMODE, SMODE2, DISPFB/DISPLAY and BGCOLOR (GS privileged registers) from the
   display environment (circuit 2, or circuit 1 when GParam +6 is 1, as the MIPS tests); game memory is unchanged. */
void FUN_00100860(void *disp)
{
    const u64 *d = (const u64 *)disp;                 /* pmode, smode2, dispfb, display, bgcolor */
    if (GPARAM->rev == 1) {                           /* GParam +6 == 1: circuit 1 (the MIPS's first path) */
        gs_priv_write(0x00, d[0]); gs_priv_write(0x70, d[2]); gs_priv_write(0x80, d[3]); gs_priv_write(0xC0, d[4]);
    } else {
        gs_priv_write(0x00, d[0]); gs_priv_write(0x20, d[1]); gs_priv_write(0x90, d[2]); gs_priv_write(0xA0, d[3]); gs_priv_write(0xE0, d[4]);
    }
}

/* sceGsExecLoadImage(li, image) (0x1017F0): waits for GIF DMA channel 2 to be idle (a timeout prints and returns -1; the host
   transfers synchronously, so it never times out), sends the 6-qword sceGsLoadImage packet (built by sceGsSetDefLoadImage),
   then the image: (li+80 qword & 0x7FFF) qwords, the IMAGE GIFtag's NLOOP. Addresses with 0x70000000 set are scratchpad
   (bit 31 in MADR). Returns 0. */
int FUN_001017f0(void *li, void *image)
{
    port_gif_send((unsigned int)li, 6);
    port_gif_send((unsigned int)image, (unsigned int)(*(u64 *)((char *)li + 80) & 0x7FFF));
    return 0;
}

/* sceGsExecStoreImage(sp, dst) (0x101970): reads the rectangle described by the sceGsSetDefStoreImage packet sp (BITBLTBUF at
   +32, TRXREG at +64) back from GS local memory into dst (local to host). Called only by stage_initTextureDescriptors, which
   uploads PSMT8/PSMT4 stage textures and reads them back as PSMCT32 (the pre-swizzle trick). The MIPS waits for VIF1 DMA (D1)
   to be idle, masks the FINISH interrupt, sends the packet through VIF1 (DIRECT: the 6 qwords after the VIF codes reach the
   GIF), waits for FINISH, turns VIF1 and the GS bus around (VIF1_STAT FDR, BUSDIR 1), then takes the data: groups of 8 qwords
   by D1 DMA to dst, the remaining whole qwords from the VIF1 FIFO, then the byte tail through a stack qword; when the byte
   count (from SPSM's pixel size) is not a multiple of 16 it first rounds the transfer height up and writes that TRXREG back
   into the packet (game memory, through the uncached alias), and reads and drops the extra qwords. Then it restores BUSDIR,
   VIF1_STAT, the interrupt mask and the GS CSR and puts its MSKPATH3 0 qword (0x358440) into the VIF1 FIFO. Returns 0; -1 on
   a hardware timeout (here: the GS handing out fewer bytes than the transfer needs, which the synchronous GS cannot do for a
   well-formed packet). A PSM outside the table reads nothing (the MIPS's default case). Game-visible effects: dst, the TRXREG
   rewrite and the result. */
/* The read-back round trip (docs/PORT.md 'Read-back'): every sceGsExecStoreImage is logged and checked. The area just read
   is uploaded again from dst in the same format to the same place (a host-to-local transfer with the source fields as
   destination); on the hardware that leaves local memory unchanged, so any changed word is a GS layout or packing error.
   The GS state (registers, local memory, transfer state) is saved first and restored after. Areas whose byte count is not
   whole qwords are logged but not checked (the upload would need the dropped tail). */
static void rb_check(const u64 *sp, const unsigned char *dst, int bytes, int psm, int w, int h)
{
    u64 bb = sp[4], pos = sp[6];
    u32 sbp = (u32)bb & 0x3FFF, sbw = (u32)(bb >> 16) & 63;
    port_log("read-back: SBP 0x%X SBW %u SPSM 0x%X at (%u,%u) %dx%d, %d bytes", sbp, sbw, psm, (u32)pos & 0x7FF, (u32)(pos >> 16) & 0x7FF, w, h, bytes);
    if (bytes & 15 || !bytes) { port_log("read-back: not whole qwords, round trip not checked"); return; }
    size_t n = gs_state_size(); void *saved = malloc(n); u32 *before = malloc(4 << 20);
    gs_state_save(saved); memcpy(before, gs_vram(), 4 << 20);
    u32 q = (u32)bytes / 16;
    u64 *pk = aligned_alloc(16, (size_t)(q + 6) * 16);
    pk[0] = 4 | (u64)1 << 60; pk[1] = 0xE;                                         /* PACKED, NREG 1: A+D, 4 loops */
    pk[2] = (bb & 0x3F3FFFull) << 32; pk[3] = 0x50;                                 /* BITBLTBUF: the source as destination */
    pk[4] = (pos & 0x07FF07FFull) << 32; pk[5] = 0x51;                              /* TRXPOS: SSA as DSA */
    pk[6] = (u64)(u32)w | (u64)(u32)h << 32; pk[7] = 0x52;                          /* TRXREG */
    pk[8] = 0; pk[9] = 0x53;                                                        /* TRXDIR 0: host to local */
    pk[10] = q | (u64)1 << 15 | (u64)2 << 58; pk[11] = 0;                            /* IMAGE, EOP */
    memcpy(pk + 12, dst, (size_t)bytes);
    gs_gif((u32)(unsigned long)pk, q + 6);
    u32 *after = gs_vram(); int diff = 0, first = -1;
    for (int i = 0; i < 1 << 20; i++) if (after[i] != before[i]) { if (first < 0) first = i; diff++; }
    if (diff) port_log("read-back: ROUND TRIP FAILED: %d words of local memory changed (first at word 0x%X: 0x%08X -> 0x%08X)", diff, first, before[first], after[first]);
    else port_log("read-back: round trip identical (%u qwords re-uploaded, local memory unchanged)", q);
    gs_state_load(saved);
    free(pk); free(before); free(saved);
}

int FUN_00101970(void *sp_, int dst_)
{
    u64 *sp = (u64 *)sp_;
    unsigned char *dst = (unsigned char *)dst_, tail[16];
    int w = (int)(sp[8] & 0xFFF), h = (int)(sp[8] >> 32 & 0xFFF), psm = (int)(sp[4] >> 24 & 0x3F);
    int bytes, hr, rounded;                           /* bytes to keep; the rounded height and its size in qwords */
    switch (psm) {
    case 0x00: case 0x30: bytes = w * h * 4; hr = (h + 3) & 0x1FFC; rounded = (w * hr) >> 2; break;              /* CT32, Z32 */
    case 0x01: case 0x31: bytes = w * h * 3; hr = (h + 15) & 0x1FF0; rounded = (w * hr * 3) >> 4; break;        /* CT24, Z24 */
    case 0x02: case 0x0A: case 0x32: case 0x3A: bytes = w * h * 2; hr = (h + 7) & ~7; rounded = (w * hr) >> 3; break;   /* 16-bit */
    case 0x13: case 0x1B: bytes = w * h; hr = (h + 7) & ~7; rounded = (w * hr) >> 4; break;                    /* T8, T8H */
    case 0x14: case 0x24: case 0x2C: bytes = (w * h) >> 1; hr = (h + 7) & ~7; rounded = (w * hr) >> 5; break;   /* T4, T4HL, T4HH */
    default: bytes = 0; hr = h; rounded = 0; break;
    }
    int whole = bytes >> 4, rest = bytes & 15, extra = 0;
    if (rest) { sp[8] = (u64)w | (u64)hr << 32; extra = rounded - whole - 1; }   /* the TRXREG rewrite */
    port_gif_send((unsigned int)sp_ + 16, 6);
    if (gs_read(dst, (u32)whole * 16) != (u32)whole * 16 || (rest && gs_read(tail, 16) != 16)) {
        port_log("sceGsExecStoreImage: the GS handed out fewer bytes than %d (PSM 0x%X, %dx%d): returning -1", bytes, psm, w, h);
        return -1;
    }
    for (int i = 0; i < rest; i++) dst[whole * 16 + i] = tail[i];
    for (int i = 0; i < extra; i++) gs_read(tail, 16);
    rb_check(sp, dst, bytes, psm, w, h);
    return 0;
}

/* (0x1A7D60, name to confirm; called by sys_main) GS local-to-local copy of the 640x448 frame: only when the byte at 0x9CB282
   is set. Builds at 0x1BEFC50 a DMA cnt tag (5 qwords), a GIFtag (NLOOP 4, A+D) and BITBLTBUF (source 0 when a0 != 0, else
   0x1180, width 640; destination 0x2300, width 640), TRXREG 640x448, TRXPOS 0, TRXDIR 2 (local to local), then an end tag at
   0x1BEFCB0; FlushCache, sceDmaSend on the channel stored at 0x9BE688, waits for that channel to be idle (the host send is
   synchronous), FlushCache, then sends the prebuilt packet at 0x1BEFCC0. Byte layout as the MIPS writes it: the packet
   is game-visible memory. */
extern void FUN_00102810(unsigned int chan, unsigned int tag);   /* sceDmaSend (dma.c) */
void FUN_001a7d60(int a0)
{
    u64 *p = (u64 *)0x1BEFC50;
    unsigned int chan;
    if (*(unsigned char *)0x9CB282 == 0) return;
    p[0] = 0x10000005ull; p[1] = 0;                                     /* sq zero; sw cnt tag, qwc 5 */
    p[2] = (1ull << 60) | 4; p[3] = 0x0E;                               /* GIFtag NREG 1, NLOOP 4; A+D */
    p[4] = (0xA2300ull << 32) | 0xA0000u | (unsigned int)(a0 ? 0 : 0x1180); p[5] = 0x50;   /* BITBLTBUF */
    p[6] = (448ull << 32) | 640; p[7] = 0x52;                           /* TRXREG */
    p[8] = 0; p[9] = 0x51;                                              /* TRXPOS */
    p[10] = 2; p[11] = 0x53;                                            /* TRXDIR: local to local */
    p[12] = 0x70000000ull; p[13] = 0;                                   /* sq zero; sw end tag */
    chan = *(unsigned int *)0x9BE688;
    FUN_00102810(chan, 0x1BEFC50);
    FUN_00102810(chan, 0x1BEFCC0);
}
