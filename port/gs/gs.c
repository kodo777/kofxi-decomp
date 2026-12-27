/* The GS (see gs.h). Layouts, register fields and rasterization rules follow the GS manual; PCSX2's software renderer is
   the behaviour reference only (docs/PORT.md M1: no code or tables taken from it). */
#include "gs.h"
#include "ps2rt.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- local memory: 4 MB, 1M words */
static u32 vram[1 << 20];
#define VWORDS (1u << 20)
static FILE *rec; static unsigned rec_end;   /* PORT_GSREC (below, before gs_gif) */
static void rec_put(unsigned type, const void *p, u32 n);

enum { CT32 = 0x00, CT24 = 0x01, CT16 = 0x02, CT16S = 0x0A, T8 = 0x13, T4 = 0x14, T8H = 0x1B, T4HL = 0x24, T4HH = 0x2C,
       Z32 = 0x30, Z24 = 0x31, Z16 = 0x32, Z16S = 0x3A };

/* block order inside a page, from the manual's figures as bit interleavings (bx, by: block column and row in the page) */
static inline u32 blk32(u32 bx, u32 by)    /* 8x4 blocks of 8x8 (CT32/24, T8, Z32/24 xor 24) */
{ return (bx & 1) | (by & 1) << 1 | (bx >> 1 & 1) << 2 | (by >> 1 & 1) << 3 | (bx >> 2 & 1) << 4; }
static inline u32 blk16(u32 bx, u32 by)    /* 4x8 blocks of 16x8 (CT16, T4, Z16 xor 24) */
{ return (by & 1) | (bx & 1) << 1 | (by >> 1 & 1) << 2 | (bx >> 1 & 1) << 3 | (by >> 2 & 1) << 4; }
static inline u32 blk16s(u32 bx, u32 by)   /* 4x8 blocks of 16x8 (CT16S, Z16S xor 24) */
{ return (by & 1) | (bx & 1) << 1 | (by >> 2 & 1) << 2 | (by >> 1 & 1) << 3 | (bx >> 1 & 1) << 4; }

static inline u32 bwpages(u32 bw) { return bw ? bw : 1; }

/* word address of a 32-bit pixel (CT32/CT24/T8H/T4HL/T4HH/Z32/Z24); a column is 8x2 pixels, four per block */
static inline u32 a32(u32 bp, u32 bw, u32 x, u32 y, u32 zx)
{
    u32 page = (y >> 5) * bwpages(bw) + (x >> 6);
    u32 blk = bp + page * 32 + (blk32(x >> 3 & 7, y >> 3 & 3) ^ zx);
    return (blk * 64 + (y >> 1 & 3) * 16 + ((x & 1) | (y & 1) << 1 | (x >> 1 & 3) << 2)) & (VWORDS - 1);
}
/* halfword address of a 16-bit pixel; a column is 16x2 */
static inline u32 a16(u32 bp, u32 bw, u32 x, u32 y, int s, u32 zx)
{
    u32 page = (y >> 6) * bwpages(bw) + (x >> 6);
    u32 b = s ? blk16s(x >> 4 & 3, y >> 3 & 7) : blk16(x >> 4 & 3, y >> 3 & 7);
    u32 blk = bp + page * 32 + (b ^ zx);
    u32 h = (x >> 3 & 1) | (x & 1) << 1 | (y & 1) << 2 | (x >> 1 & 1) << 3 | (x >> 2 & 1) << 4;
    return ((blk * 64 + (y >> 1 & 3) * 16) * 2 + h) & (2 * VWORDS - 1);
}
/* byte address of an 8-bit pixel: pages 128x64, blocks 16x16, columns 16x4 (odd columns mirrored) */
static inline u32 a8(u32 bp, u32 bw, u32 x, u32 y)
{
    u32 page = (y >> 6) * bwpages(bw >> 1) + (x >> 7);
    u32 blk = bp + page * 32 + blk32(x >> 4 & 7, y >> 4 & 3);
    u32 c = y >> 2 & 3, yy = y >> 1 & 1;
    u32 b = yy | (x >> 3 & 1) << 1 | (x & 1) << 2 | (y & 1) << 3 | (x >> 1 & 1) << 4 | ((x >> 2 & 1) ^ yy ^ (c & 1)) << 5;
    return ((blk * 64 + c * 16) * 4 + b) & (4 * VWORDS - 1);
}
/* nibble address of a 4-bit pixel: pages 128x128, blocks 32x16, columns 32x4 */
static inline u32 a4(u32 bp, u32 bw, u32 x, u32 y)
{
    u32 page = (y >> 7) * bwpages(bw >> 1) + (x >> 7);
    u32 blk = bp + page * 32 + blk16(x >> 5 & 3, y >> 4 & 7);
    u32 c = y >> 2 & 3, yy = y >> 1 & 1;
    u32 n = yy | (x >> 3 & 3) << 1 | (x & 1) << 3 | (y & 1) << 4 | (x >> 1 & 1) << 5 | ((x >> 2 & 1) ^ yy ^ (c & 1)) << 6;
    return ((blk * 64 + c * 16) * 8 + n) & (8 * VWORDS - 1);
}

static inline u32 px_read(u32 psm, u32 bp, u32 bw, u32 x, u32 y)
{
    x &= 2047; y &= 2047;
    switch (psm) {
    case CT32: case CT24: case Z32: case Z24: return vram[a32(bp, bw, x, y, psm >= Z32 ? 24 : 0)];
    case CT16: case CT16S: case Z16: case Z16S: return ((u16 *)vram)[a16(bp, bw, x, y, psm & 8, psm >= Z32 ? 24 : 0)];
    case T8: return ((u8 *)vram)[a8(bp, bw, x, y)];
    case T4: { u32 n = a4(bp, bw, x, y); return ((u8 *)vram)[n >> 1] >> ((n & 1) * 4) & 15; }
    case T8H: return vram[a32(bp, bw, x, y, 0)] >> 24;
    case T4HL: return vram[a32(bp, bw, x, y, 0)] >> 24 & 15;
    case T4HH: return vram[a32(bp, bw, x, y, 0)] >> 28;
    }
    return 0;
}
static inline void px_write(u32 psm, u32 bp, u32 bw, u32 x, u32 y, u32 v, u32 keep)   /* keep: bits of the old value to keep */
{
    x &= 2047; y &= 2047;
    switch (psm) {
    case CT32: case Z32: { u32 *p = &vram[a32(bp, bw, x, y, psm >= Z32 ? 24 : 0)]; *p = (*p & keep) | (v & ~keep); return; }
    case CT24: case Z24: { u32 *p = &vram[a32(bp, bw, x, y, psm >= Z32 ? 24 : 0)]; keep |= 0xFF000000u; *p = (*p & keep) | (v & ~keep); return; }
    case CT16: case CT16S: case Z16: case Z16S:
        { u16 *p = &((u16 *)vram)[a16(bp, bw, x, y, psm & 8, psm >= Z32 ? 24 : 0)]; *p = (u16)((*p & keep) | (v & ~keep)); return; }
    case T8: ((u8 *)vram)[a8(bp, bw, x, y)] = (u8)v; return;
    case T4: { u32 n = a4(bp, bw, x, y); u8 *p = &((u8 *)vram)[n >> 1]; *p = (n & 1) ? (u8)((*p & 15) | (v & 15) << 4) : (u8)((*p & 0xF0) | (v & 15)); return; }
    case T8H: { u32 *p = &vram[a32(bp, bw, x, y, 0)]; *p = (*p & 0x00FFFFFFu) | (v & 255) << 24; return; }
    case T4HL: { u32 *p = &vram[a32(bp, bw, x, y, 0)]; *p = (*p & 0xF0FFFFFFu) | (v & 15) << 24; return; }
    case T4HH: { u32 *p = &vram[a32(bp, bw, x, y, 0)]; *p = (*p & 0x0FFFFFFFu) | (v & 15) << 28; return; }
    }
}
static inline u32 psm_bits(u32 psm)
{
    switch (psm) { case CT32: case Z32: return 32; case CT24: case Z24: return 24; case T8: case T8H: return 8;
                   case T4: case T4HL: case T4HH: return 4; default: return 16; }
}

/* ---------------------------------------------------------------- registers */
typedef struct { u64 tex0, clamp, tex1, tex2, xyoffset, miptbp1, miptbp2, scissor, alpha, test, fba, frame, zbuf; } Ctx;
static struct {
    Ctx c[2];
    u64 prim, prmode, prmodecont, rgbaq, st, uv, fog, texclut, scanmsk, texa, fogcol, dimx, dthe, colclamp, pabe;
    u64 bitbltbuf, trxpos, trxreg, trxdir, signal, finish, label;
    float q;
    u64 priv[0x100];                          /* privileged registers by (offset >> 4) */
} gs = { .q = 1.0f };

static struct { unsigned prims[8], sprites_tex, tris, pixels, xfer_in, xfer_ll, xfer_out, regs[0x100], unsup_psm, frames; } st;

/* CLUT buffer: 512 halfwords (a CT32 entry i: low half at i, high half at i + 256) */
static u16 clut[512];
static u32 cbp0 = ~0u, cbp1 = ~0u;

static void clut_load(u64 tex0)
{
    u32 cld = (u32)(tex0 >> 61), cbp = (u32)(tex0 >> 37) & 0x3FFF;
    switch (cld) {
    case 0: return;
    case 1: break;
    case 2: cbp0 = cbp; break;
    case 3: cbp1 = cbp; break;
    case 4: if (cbp == cbp0) return; cbp0 = cbp; break;
    case 5: if (cbp == cbp1) return; cbp1 = cbp; break;
    default: return;
    }
    u32 psm = (u32)(tex0 >> 20) & 0x3F, cpsm = (u32)(tex0 >> 51) & 15, csm = (u32)(tex0 >> 55) & 1, csa = (u32)(tex0 >> 56) & 31;
    int n = (psm == T8 || psm == T8H) ? 256 : 16;
    for (int i = 0; i < n; i++) {
        u32 x, y, v;
        if (csm) {                                    /* CSM2: a line of CT16 entries at (COU*16, COV), width CBW*64 */
            u32 cbw = (u32)gs.texclut & 63, cou = (u32)(gs.texclut >> 6) & 63, cov = (u32)(gs.texclut >> 12) & 0x3FF;
            v = px_read(CT16, cbp, cbw, cou * 16 + i, cov);
            clut[(n == 16 ? csa * 16 : 0) + i] = (u16)v;
            continue;
        }
        if (n == 256) { x = (i & 7) | (i & 0x10) >> 1; y = (i >> 3 & 1) | (i >> 5) << 1; }   /* CSM1: bits 3 and 4 of the index swapped */
        else { x = i & 7; y = i >> 3; }
        if (cpsm == CT32 || cpsm == CT24) {
            v = px_read(CT32, cbp, 1, x, y);
            u32 e = (n == 16 ? (csa & 15) * 16 : 0) + i;
            clut[e] = (u16)v; clut[e + 256] = (u16)(v >> 16);
        } else {
            v = px_read(cpsm == CT16S ? CT16S : CT16, cbp, 1, x, y);
            clut[(n == 16 ? csa * 16 : 0) + i] = (u16)v;
        }
    }
}

/* ---------------------------------------------------------------- host-to-local, local-to-local and local-to-host transfers */
static struct { int active; u32 x, y, w, h, dx, dy, psm, bp, bw; } xf;
static struct { int active; u32 x, y, w, h, sx, sy, psm, bp, bw; } xr;   /* local to host: the pixels gs_read() hands out */
static u8 rbuf[8]; static int rn;   /* bytes of the current pixel(s) not yet handed out */
void port_gs_backtrace(void) __attribute__((weak));   /* the port's host backtrace (ps2rt.c); absent in gsreplay */
static u8 xbuf[32]; static int xn, xnib;   /* transfer bytes not yet consumed */

static void xfer_start(void)
{
    u32 dir = (u32)gs.trxdir & 3;
    u32 sbp = (u32)gs.bitbltbuf & 0x3FFF, sbw = (u32)(gs.bitbltbuf >> 16) & 63, spsm = (u32)(gs.bitbltbuf >> 24) & 63;
    u32 dbp = (u32)(gs.bitbltbuf >> 32) & 0x3FFF, dbw = (u32)(gs.bitbltbuf >> 48) & 63, dpsm = (u32)(gs.bitbltbuf >> 56) & 63;
    u32 ssax = (u32)gs.trxpos & 0x7FF, ssay = (u32)(gs.trxpos >> 16) & 0x7FF, dsax = (u32)(gs.trxpos >> 32) & 0x7FF, dsay = (u32)(gs.trxpos >> 48) & 0x7FF;
    u32 rrw = (u32)gs.trxreg & 0xFFF, rrh = (u32)(gs.trxreg >> 32) & 0xFFF;
    xf.active = 0; xr.active = 0; rn = 0;
    if (dir == 0) {
        xf.active = 1; xf.x = 0; xf.y = 0; xf.w = rrw; xf.h = rrh; xf.dx = dsax; xf.dy = dsay; xf.psm = dpsm; xf.bp = dbp; xf.bw = dbw;
        xn = 0; xnib = 0; st.xfer_in++;
    } else if (dir == 2) {                            /* local to local, through a copy (overlap-safe) */
        u32 *tmp = malloc(sizeof(u32) * (rrw ? rrw : 1) * (rrh ? rrh : 1));
        for (u32 y = 0; y < rrh; y++) for (u32 x = 0; x < rrw; x++) tmp[y * rrw + x] = px_read(spsm, sbp, sbw, ssax + x, ssay + y);
        for (u32 y = 0; y < rrh; y++) for (u32 x = 0; x < rrw; x++) px_write(dpsm, dbp, dbw, dsax + x, dsay + y, tmp[y * rrw + x], 0);
        free(tmp); st.xfer_ll++;
    } else if (dir == 1) {                            /* local to host: the EE reads the pixels (gs_read) */
        xr.active = rrw && rrh; xr.x = 0; xr.y = 0; xr.w = rrw; xr.h = rrh; xr.sx = ssax; xr.sy = ssay; xr.psm = spsm; xr.bp = sbp; xr.bw = sbw;
        st.xfer_out++;
    }
}
/* Local to host (TRXDIR 1): up to n bytes of the transfer area into dst, pixels in row order packed as SPSM stores them (4-bit:
   two per byte, low nibble first; 24-bit: three bytes; little-endian), the inverse of xfer_data. Returns the bytes written;
   fewer than n once the area is exhausted (the hardware would leave the EE waiting on an empty FIFO). */
u32 gs_read(void *dst, u32 n)
{
    if (rec) rec_put(4, &n, 4);
    u8 *d = (u8 *)dst; u32 k = 0, bits = psm_bits(xr.psm);
    while (k < n) {
        if (rn == 0) {                                /* the next pixel (two for 4-bit formats) into rbuf */
            u32 v, v2 = 0;
            if (!xr.active) break;
            v = px_read(xr.psm, xr.bp, xr.bw, xr.sx + xr.x, xr.sy + xr.y);
            if (++xr.x >= xr.w) { xr.x = 0; if (++xr.y >= xr.h) xr.active = 0; }
            if (bits == 4) {
                if (xr.active) {
                    v2 = px_read(xr.psm, xr.bp, xr.bw, xr.sx + xr.x, xr.sy + xr.y);
                    if (++xr.x >= xr.w) { xr.x = 0; if (++xr.y >= xr.h) xr.active = 0; }
                }
                rbuf[0] = (u8)((v & 15) | (v2 & 15) << 4); rn = 1;
            } else {
                for (u32 j = 0; j < bits / 8; j++) rbuf[bits / 8 - 1 - j] = (u8)(v >> (8 * j));   /* stored reversed: handed out from the end */
                rn = (int)(bits / 8);
            }
        }
        d[k++] = rbuf[--rn];
    }
    return k;
}
static void xfer_data(u64 d)                          /* one HWREG doubleword: pixels in row order, DPSM bits each, low first */
{
    if (!xf.active) return;
    u32 bits = psm_bits(xf.psm);
    for (int i = 0; i < 8; i++) xbuf[xn++] = (u8)(d >> (8 * i));
    int k = 0;
    while (xf.active) {
        u32 v = 0;
        if (bits == 4) { if (k >= xn) break; v = xnib ? xbuf[k] >> 4 : xbuf[k] & 15u; if (xnib) k++; xnib ^= 1; }
        else { int nb = (int)bits / 8; if (k + nb > xn) break; for (int j = 0; j < nb; j++) v |= (u32)xbuf[k + j] << (8 * j); k += nb; }
        px_write(xf.psm, xf.bp, xf.bw, xf.dx + xf.x, xf.dy + xf.y, v, 0);
        if (++xf.x >= xf.w) { xf.x = 0; if (++xf.y >= xf.h) xf.active = 0; }
    }
    memmove(xbuf, xbuf + k, (size_t)(xn - k)); xn -= k;
}

/* ---------------------------------------------------------------- drawing */
typedef struct { int x, y; u32 z; int r, g, b, a; float s, t, q; int u, v; int f; } Vtx;
static Vtx vq[3]; static int nv;

static inline int clamp255(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

typedef struct {                                      /* everything one primitive's pixels need */
    int ctxt, tme, fge, abe, fst, iip;
    u32 fbp, fbw, fpsm, fbmsk, zbp, zpsm, zmsk;
    u32 tbp, tbw, tpsm, tw, th, tcc, tfx, cpsm, csa, wms, wmt, minu, maxu, minv, maxv, mmag, mmin, lcm, lodl;
    int lodk;                                          /* TEX1 K: signed 7.4 fixed point (1/16) */
    u32 ate, atst, aref, afail, date, datm, zte, ztst;
    u32 aA, aB, aC, aD, afix, pabe, fba, colclamp;
    int sx0, sx1, sy0, sy1, ofx, ofy;
    u32 ta0, ta1, aem;
} Draw;

static void draw_setup(Draw *d)
{
    u64 attr = (gs.prmodecont & 1) ? gs.prim : gs.prmode;
    Ctx *c;
    d->iip = (int)(attr >> 3 & 1); d->tme = (int)(attr >> 4 & 1); d->fge = (int)(attr >> 5 & 1); d->abe = (int)(attr >> 6 & 1);
    d->fst = (int)(attr >> 8 & 1); d->ctxt = (int)(attr >> 9 & 1);
    c = &gs.c[d->ctxt];
    d->fbp = (u32)c->frame & 0x1FF; d->fbw = (u32)(c->frame >> 16) & 63; d->fpsm = (u32)(c->frame >> 24) & 63; d->fbmsk = (u32)(c->frame >> 32);
    d->zbp = (u32)c->zbuf & 0x1FF; d->zpsm = ((u32)(c->zbuf >> 24) & 15) | 0x30; d->zmsk = (u32)(c->zbuf >> 32) & 1;
    d->tbp = (u32)c->tex0 & 0x3FFF; d->tbw = (u32)(c->tex0 >> 14) & 63; d->tpsm = (u32)(c->tex0 >> 20) & 63;
    d->tw = (u32)(c->tex0 >> 26) & 15; d->th = (u32)(c->tex0 >> 30) & 15; d->tcc = (u32)(c->tex0 >> 34) & 1; d->tfx = (u32)(c->tex0 >> 35) & 3;
    d->cpsm = (u32)(c->tex0 >> 51) & 15; d->csa = (u32)(c->tex0 >> 56) & 31;
    d->wms = (u32)c->clamp & 3; d->wmt = (u32)(c->clamp >> 2) & 3; d->minu = (u32)(c->clamp >> 4) & 0x3FF; d->maxu = (u32)(c->clamp >> 14) & 0x3FF;
    d->minv = (u32)(c->clamp >> 24) & 0x3FF; d->maxv = (u32)(c->clamp >> 34) & 0x3FF;
    d->mmag = (u32)(c->tex1 >> 5) & 1; d->mmin = (u32)(c->tex1 >> 6) & 7; d->lcm = (u32)c->tex1 & 1; d->lodl = (u32)(c->tex1 >> 19) & 3;
    d->lodk = (int)((u32)(c->tex1 >> 32) & 0xFFF); if (d->lodk & 0x800) d->lodk -= 0x1000;
    d->ate = (u32)c->test & 1; d->atst = (u32)(c->test >> 1) & 7; d->aref = (u32)(c->test >> 4) & 255; d->afail = (u32)(c->test >> 12) & 3;
    d->date = (u32)(c->test >> 14) & 1; d->datm = (u32)(c->test >> 15) & 1; d->zte = (u32)(c->test >> 16) & 1; d->ztst = (u32)(c->test >> 17) & 3;
    d->aA = (u32)c->alpha & 3; d->aB = (u32)(c->alpha >> 2) & 3; d->aC = (u32)(c->alpha >> 4) & 3; d->aD = (u32)(c->alpha >> 6) & 3; d->afix = (u32)(c->alpha >> 32) & 255;
    d->pabe = (u32)gs.pabe & 1; d->fba = (u32)c->fba & 1; d->colclamp = (u32)gs.colclamp & 1;
    d->sx0 = (int)(c->scissor & 0x7FF); d->sx1 = (int)(c->scissor >> 16 & 0x7FF); d->sy0 = (int)(c->scissor >> 32 & 0x7FF); d->sy1 = (int)(c->scissor >> 48 & 0x7FF);
    d->ofx = (int)(c->xyoffset & 0xFFFF); d->ofy = (int)(c->xyoffset >> 32 & 0xFFFF);
    d->ta0 = (u32)gs.texa & 255; d->aem = (u32)(gs.texa >> 15) & 1; d->ta1 = (u32)(gs.texa >> 32) & 255;
    if (d->tme && (d->tpsm == T8 || d->tpsm == T4 || d->tpsm == T8H || d->tpsm == T4HL || d->tpsm == T4HH)) {}
}

static u32 expand16(u32 v, const Draw *d)            /* a 5:5:5:1 colour to RGBA, the alpha from TEXA */
{
    u32 r = (v & 31) << 3, g = (v >> 5 & 31) << 3, b = (v >> 10 & 31) << 3;
    u32 a = (v & 0x8000) ? d->ta1 : (d->aem && !(v & 0x7FFF)) ? 0 : d->ta0;
    return r | g << 8 | b << 16 | a << 24;
}
static u32 texel(const Draw *d, int u, int v)        /* RGBA of texel (u, v) after wrapping */
{
    int W = 1 << d->tw, H = 1 << d->th;
    switch (d->wms) {
    case 0: u &= W - 1; break;
    case 1: u = u < 0 ? 0 : u >= W ? W - 1 : u; break;
    case 2: u = u < (int)d->minu ? (int)d->minu : u > (int)d->maxu ? (int)d->maxu : u; break;
    case 3: u = (int)((u & d->minu) | d->maxu); break;
    }
    switch (d->wmt) {
    case 0: v &= H - 1; break;
    case 1: v = v < 0 ? 0 : v >= H ? H - 1 : v; break;
    case 2: v = v < (int)d->minv ? (int)d->minv : v > (int)d->maxv ? (int)d->maxv : v; break;
    case 3: v = (int)((v & d->minv) | d->maxv); break;
    }
    u32 t = px_read(d->tpsm, d->tbp, d->tbw, (u32)u, (u32)v);
    switch (d->tpsm) {
    case CT32: return t;
    case CT24: { u32 a = (d->aem && !(t & 0xFFFFFF)) ? 0 : d->ta0; return (t & 0xFFFFFF) | a << 24; }
    case CT16: case CT16S: return expand16(t, d);
    case T8: case T8H: case T4: case T4HL: case T4HH: {
        u32 i = (d->tpsm == T8 || d->tpsm == T8H) ? t : t + (d->cpsm == CT32 || d->cpsm == CT24 ? (d->csa & 15) * 16 : d->csa * 16);
        if (d->cpsm == CT32 || d->cpsm == CT24) { u32 c = clut[i & 255] | (u32)clut[(i & 255) + 256] << 16; return d->cpsm == CT24 ? (c & 0xFFFFFF) | d->ta0 << 24 : c; }
        return expand16(clut[i & 511], d);
    }
    }
    st.unsup_psm++;
    return 0xFF00FF80u;
}
/* the filter of a pixel (GS TEX1): LOD = K (LCM 1) or log2(1/|Q|) * 2^L + K (LCM 0); LOD <= 0 magnifies (MMAG), above
   minifies (MMIN: 0 NEAREST, 1 LINEAR, 2-5 the mipmap modes, whose base-level filter is NEAREST for 2/3 and LINEAR for 4/5;
   no mipmap levels are read: the game's TEX1 writes all have MXL 0). Q is 1 for UV (FST) coordinates. */
static float pix_q = 1.0f;
static int filter_linear(const Draw *d)
{
    float lod = (float)d->lodk / 16.0f;
    if (!d->lcm) { float q = pix_q < 0 ? -pix_q : pix_q; if (q > 0 && q != 1.0f) lod += -log2f(q) * (float)(1 << d->lodl); }
    if (lod <= 0.0f) return (int)d->mmag;
    return d->mmin == 1 || d->mmin == 4 || d->mmin == 5;
}
static u32 sample(const Draw *d, int u16, int v16)   /* u16, v16: texel coordinates in 1/16 */
{
    if (!filter_linear(d)) return texel(d, u16 >> 4, v16 >> 4);
    int u = u16 - 8, v = v16 - 8, fu = u & 15, fv = v & 15, iu = u >> 4, iv = v >> 4;
    u32 c00 = texel(d, iu, iv), c10 = texel(d, iu + 1, iv), c01 = texel(d, iu, iv + 1), c11 = texel(d, iu + 1, iv + 1), out = 0;
    for (int k = 0; k < 32; k += 8) {
        int a = (int)(c00 >> k & 255) * (16 - fu) + (int)(c10 >> k & 255) * fu, b = (int)(c01 >> k & 255) * (16 - fu) + (int)(c11 >> k & 255) * fu;
        out |= (u32)((a * (16 - fv) + b * fv) >> 8) << k;
    }
    return out;
}

static inline u32 fb_read(const Draw *d, int x, int y)
{
    u32 v = px_read(d->fpsm, d->fbp * 32, d->fbw, (u32)x, (u32)y);
    if (d->fpsm == CT16 || d->fpsm == CT16S) return ((v & 31) << 3) | ((v >> 5 & 31) << 11) | ((v >> 10 & 31) << 19) | ((v & 0x8000) ? 0x80000000u : 0);
    if (d->fpsm == CT24) return (v & 0xFFFFFF) | 0x80000000u;
    return v;
}

/* GS_TRACE=X,Y (debugging, check 1): every pixel written at framebuffer (X, Y) of any frame buffer is logged with its draw state */
static int trace_x = -2, trace_y;
static int trace_tu, trace_tv;
static void trace(const Draw *d, int x, int y, const char *what, int r, int g, int b, int a, u32 t, u32 out)
{
    if (trace_x == -2) { const char *e = getenv("GS_TRACE"); trace_x = -1; if (e && sscanf(e, "%d,%d", &trace_x, &trace_y) != 2) trace_x = -1; }
    if (x != trace_x || y != trace_y) return;
    Ctx *c = &gs.c[d->ctxt];
    port_log("trace (%d,%d) %s: prim 0x%llX fbp 0x%X psm 0x%X tme %d tex0 0x%llX texel 0x%08X tfx %d tcc %d rgba %d,%d,%d,%d test 0x%llX "
             "abe %d alpha 0x%llX texa 0x%llX fbmsk 0x%X tex1 0x%llX uv16 %d,%d -> 0x%08X", x, y, what, gs.prim, d->fbp, d->fpsm, d->tme, c->tex0, t, d->tfx,
             d->tcc, r, g, b, a, c->test, d->abe, c->alpha, gs.texa, d->fbmsk, c->tex1, trace_tu, trace_tv, out);
}

/* one pixel: texture function, fog, tests, blend, write */
static void pixel(const Draw *d, int x, int y, u32 z, int r, int g, int b, int a, int f, int tu, int tv)
{
    u32 texel = 0;
    if (x < d->sx0 || x > d->sx1 || y < d->sy0 || y > d->sy1) return;
    if ((gs.scanmsk & 3) == 2 && !(y & 1)) return;
    if ((gs.scanmsk & 3) == 3 && (y & 1)) return;
    if (d->tme) {
        u32 t = sample(d, tu, tv); texel = t; trace_tu = tu; trace_tv = tv;
        int tr = (int)(t & 255), tg = (int)(t >> 8 & 255), tb = (int)(t >> 16 & 255), ta = (int)(t >> 24);
        switch (d->tfx) {
        case 0: r = tr * r >> 7; g = tg * g >> 7; b = tb * b >> 7; a = d->tcc ? ta * a >> 7 : a; break;
        case 1: r = tr; g = tg; b = tb; a = d->tcc ? ta : a; break;
        case 2: r = (tr * r >> 7) + a; g = (tg * g >> 7) + a; b = (tb * b >> 7) + a; a = d->tcc ? a + ta : a; break;
        case 3: r = (tr * r >> 7) + a; g = (tg * g >> 7) + a; b = (tb * b >> 7) + a; a = d->tcc ? ta : a; break;
        }
        r = clamp255(r); g = clamp255(g); b = clamp255(b); a = clamp255(a);
    }
    if (d->fge) {
        int fr = (int)(gs.fogcol & 255), fg = (int)(gs.fogcol >> 8 & 255), fb = (int)(gs.fogcol >> 16 & 255);
        r = (f * r + (255 - f) * fr) >> 8; g = (f * g + (255 - f) * fg) >> 8; b = (f * b + (255 - f) * fb) >> 8;
    }
    int fbw_ok = 1, zbw_ok = !d->zmsk, rgb_only = 0;
    if (d->ate) {
        int pass;
        switch (d->atst) {
        case 0: pass = 0; break; case 1: pass = 1; break;
        case 2: pass = a < (int)d->aref; break; case 3: pass = a <= (int)d->aref; break;
        case 4: pass = a == (int)d->aref; break; case 5: pass = a >= (int)d->aref; break;
        case 6: pass = a > (int)d->aref; break; default: pass = a != (int)d->aref; break;
        }
        if (!pass) switch (d->afail) {
            case 0: return;
            case 1: zbw_ok = 0; break;
            case 2: fbw_ok = 0; break;
            case 3: zbw_ok = 0; rgb_only = 1; break;
        }
    }
    u32 dst = 0; int have_dst = 0;
    if (d->date && (d->fpsm == CT32 || d->fpsm == CT16 || d->fpsm == CT16S)) {
        dst = fb_read(d, x, y); have_dst = 1;
        if ((dst >> 31 & 1) != d->datm) return;
    }
    if (d->zte) {
        u32 zmax = d->zpsm == Z32 ? 0xFFFFFFFFu : d->zpsm == Z24 ? 0xFFFFFF : 0xFFFF;
        u32 zz = z > zmax ? zmax : z;
        if (d->ztst == 0) return;
        if (d->ztst >= 2) {
            u32 zd = px_read(d->zpsm, d->zbp * 32, d->fbw, (u32)x, (u32)y) & zmax;
            if (d->ztst == 2 ? zz < zd : zz <= zd) return;
        }
        if (zbw_ok) px_write(d->zpsm, d->zbp * 32, d->fbw, (u32)x, (u32)y, zz, 0);
    }
    if (!fbw_ok) return;
    if (d->abe && !(d->pabe && !(a & 0x80))) {
        if (!have_dst) dst = fb_read(d, x, y);
        int cs[3] = { r, g, b }, cd[3] = { (int)(dst & 255), (int)(dst >> 8 & 255), (int)(dst >> 16 & 255) }, o[3];
        int C = d->aC == 0 ? a : d->aC == 1 ? (int)(dst >> 24) : (int)d->afix;
        for (int k = 0; k < 3; k++) {
            int A = d->aA == 0 ? cs[k] : d->aA == 1 ? cd[k] : 0, B = d->aB == 0 ? cs[k] : d->aB == 1 ? cd[k] : 0, D = d->aD == 0 ? cs[k] : d->aD == 1 ? cd[k] : 0;
            o[k] = (((A - B) * C) >> 7) + D;
        }
        r = o[0]; g = o[1]; b = o[2];
    }
    if (d->colclamp) { r = clamp255(r); g = clamp255(g); b = clamp255(b); } else { r &= 255; g &= 255; b &= 255; }
    a &= 255;
    if (d->fba) a |= 0x80;
    u32 out, keep;
    if (d->fpsm == CT16 || d->fpsm == CT16S) {
        out = (u32)(r >> 3) | (u32)(g >> 3) << 5 | (u32)(b >> 3) << 10 | (u32)(a >> 7) << 15;
        u32 m = d->fbmsk;
        keep = ((m >> 3) & 31) | ((m >> 11) & 31) << 5 | ((m >> 19) & 31) << 10 | ((m >> 31) & 1) << 15;
        if (rgb_only) keep |= 0x8000;
    } else {
        out = (u32)r | (u32)g << 8 | (u32)b << 16 | (u32)a << 24;
        keep = d->fbmsk | (rgb_only ? 0xFF000000u : 0);
    }
    if (trace_x != -1) trace(d, x, y, "write", r, g, b, a, texel, out);
    px_write(d->fpsm, d->fbp * 32, d->fbw, (u32)x, (u32)y, out, keep);
    st.pixels++;
}

/* texture coordinates of a vertex in 1/16 texel */
static inline void tex_uv(const Draw *d, const Vtx *v, float *u, float *w)
{
    if (d->fst) { *u = (float)v->u; *w = (float)v->v; }
    else { float q = v->q != 0.0f ? v->q : 1.0f; *u = v->s / q * (float)(1 << d->tw) * 16.0f; *w = v->t / q * (float)(1 << d->th) * 16.0f; }
}

static void draw_sprite(const Vtx *v0, const Vtx *v1)
{
    Draw d; draw_setup(&d);
    int x0 = v0->x - d.ofx, y0 = v0->y - d.ofy, x1 = v1->x - d.ofx, y1 = v1->y - d.ofy;
    float u0, w0, u1, w1;
    tex_uv(&d, v0, &u0, &w0); tex_uv(&d, v1, &u1, &w1);
    pix_q = d.fst ? 1.0f : v1->q;
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; float f = u0; u0 = u1; u1 = f; }
    if (y0 > y1) { int t = y0; y0 = y1; y1 = t; float f = w0; w0 = w1; w1 = f; }
    int px0 = (x0 + 15) >> 4, px1 = (x1 + 15) >> 4, py0 = (y0 + 15) >> 4, py1 = (y1 + 15) >> 4;   /* [p0, p1): centres at integers */
    if (px0 < d.sx0) px0 = d.sx0;
    if (px1 > d.sx1 + 1) px1 = d.sx1 + 1;
    if (py0 < d.sy0) py0 = d.sy0; if (py1 > d.sy1 + 1) py1 = d.sy1 + 1;
    float du = x1 > x0 ? (u1 - u0) / (float)(x1 - x0) : 0, dw = y1 > y0 ? (w1 - w0) / (float)(y1 - y0) : 0;
    if (d.tme) st.sprites_tex++;
    for (int y = py0; y < py1; y++) {
        int tv = (int)(w0 + dw * (float)(y * 16 - y0));
        for (int x = px0; x < px1; x++) {
            int tu = (int)(u0 + du * (float)(x * 16 - x0));
            pixel(&d, x, y, v1->z, v1->r, v1->g, v1->b, v1->a, v1->f, tu, tv);
        }
    }
}

static void draw_triangle(const Vtx *a, const Vtx *b, const Vtx *c)
{
    Draw d; draw_setup(&d);
    const Vtx *v[3] = { a, b, c };
    /* edge functions in exact integers (12.4 positions) and weights in double: in float, Z interpolated across a
       triangle whose vertices share one Z came out one or two units off at scattered pixels, so a GEQUAL Z test
       failed there (stippled noise in the main menu's rotating background; check 1, 2026-12-27) */
    long long X[3], Y[3];
    float U[3], W[3];
    for (int i = 0; i < 3; i++) { X[i] = (long long)v[i]->x - d.ofx; Y[i] = (long long)v[i]->y - d.ofy; }
    long long area = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0]);
    if (area == 0) return;
    st.tris++;
    long long mnx = X[0], mxx = X[0], mny = Y[0], mxy = Y[0];
    for (int i = 1; i < 3; i++) {
        if (X[i] < mnx) mnx = X[i];
        if (X[i] > mxx) mxx = X[i];
        if (Y[i] < mny) mny = Y[i];
        if (Y[i] > mxy) mxy = Y[i];
    }
    int minx = (int)(mnx >> 4), maxx = (int)((mxx + 15) >> 4);
    int miny = (int)(mny >> 4), maxy = (int)((mxy + 15) >> 4);
    if (minx < d.sx0) minx = d.sx0;
    if (maxx > d.sx1) maxx = d.sx1;
    if (miny < d.sy0) miny = d.sy0;
    if (maxy > d.sy1) maxy = d.sy1;
    float S[3], T[3], Q[3];
    double aabs = (double)(area < 0 ? -area : area);
    int flatz = v[0]->z == v[1]->z && v[1]->z == v[2]->z;
    for (int i = 0; i < 3; i++) {
        if (d.fst) { U[i] = (float)v[i]->u; W[i] = (float)v[i]->v; }
        S[i] = v[i]->s; T[i] = v[i]->t; Q[i] = v[i]->q;
    }
    for (int y = miny; y <= maxy; y++) for (int x = minx; x <= maxx; x++) {
        long long px = (long long)x * 16, py = (long long)y * 16;
        float l[3]; double ld[3];
        int inside = 1;
        for (int i = 0; i < 3; i++) {
            int j = (i + 1) % 3, k = (i + 2) % 3;
            long long e = (X[k] - X[j]) * (py - Y[j]) - (Y[k] - Y[j]) * (px - X[j]);
            if (area < 0) e = -e;
            /* top-left rule: a pixel on an edge belongs to the triangle only if the edge is a top or left edge (with e >= 0
               inside, those run with ey < 0, or ey == 0 and ex > 0). Until 2026-12-27 the test was mirrored: right and
               bottom edges were kept, left and top dropped, so a quad split at x = 64 sampled one texel past its image
               (seams in the main menu's boxes) and a full-screen quad left column 0 and row 0 undrawn (check 1). */
            if (e < 0) { inside = 0; break; }
            if (e == 0) {
                long long ex = X[k] - X[j], ey = Y[k] - Y[j];
                if (area < 0) { ex = -ex; ey = -ey; }
                if (!((ey == 0 && ex > 0) || ey < 0)) { inside = 0; break; }
            }
            ld[i] = (double)e / aabs; l[i] = (float)ld[i];
        }
        if (!inside) continue;
        int r, g, bb, al, f; u32 z;
        const Vtx *last = v[2];
        if (d.iip) {
            r = (int)(l[0] * v[0]->r + l[1] * v[1]->r + l[2] * v[2]->r); g = (int)(l[0] * v[0]->g + l[1] * v[1]->g + l[2] * v[2]->g);
            bb = (int)(l[0] * v[0]->b + l[1] * v[1]->b + l[2] * v[2]->b); al = (int)(l[0] * v[0]->a + l[1] * v[1]->a + l[2] * v[2]->a);
        } else { r = last->r; g = last->g; bb = last->b; al = last->a; }
        f = (int)(l[0] * v[0]->f + l[1] * v[1]->f + l[2] * v[2]->f);
        z = flatz ? v[0]->z : (u32)(ld[0] * v[0]->z + ld[1] * v[1]->z + ld[2] * v[2]->z);
        int tu = 0, tv = 0;
        pix_q = 1.0f;
        if (d.tme) {
            if (d.fst) { tu = (int)(l[0] * U[0] + l[1] * U[1] + l[2] * U[2]); tv = (int)(l[0] * W[0] + l[1] * W[1] + l[2] * W[2]); }
            else {
                float s = l[0] * S[0] + l[1] * S[1] + l[2] * S[2], t = l[0] * T[0] + l[1] * T[1] + l[2] * T[2], q = l[0] * Q[0] + l[1] * Q[1] + l[2] * Q[2];
                if (q == 0) q = 1;
                pix_q = q;
                tu = (int)(s / q * (float)(1 << d.tw) * 16.0f); tv = (int)(t / q * (float)(1 << d.th) * 16.0f);
            }
        }
        pixel(&d, x, y, z, r, g, bb, al, f, tu, tv);
    }
}

static void draw_line(const Vtx *a, const Vtx *b)
{
    Draw d; draw_setup(&d);
    pix_q = d.fst ? 1.0f : b->q;
    int x0 = (a->x - d.ofx + 8) >> 4, y0 = (a->y - d.ofy + 8) >> 4, x1 = (b->x - d.ofx + 8) >> 4, y1 = (b->y - d.ofy + 8) >> 4;
    int n = abs(x1 - x0) > abs(y1 - y0) ? abs(x1 - x0) : abs(y1 - y0);
    for (int i = 0; i < n; i++) {   /* the end point is not drawn */
        float t = n ? (float)i / (float)n : 0;
        const Vtx *c = d.iip ? NULL : b;
        int r = c ? c->r : (int)(a->r + (b->r - a->r) * t), g = c ? c->g : (int)(a->g + (b->g - a->g) * t);
        int bb = c ? c->b : (int)(a->b + (b->b - a->b) * t), al = c ? c->a : (int)(a->a + (b->a - a->a) * t);
        pixel(&d, x0 + (int)lroundf((float)(x1 - x0) * t), y0 + (int)lroundf((float)(y1 - y0) * t), a->z, r, g, bb, al, a->f, a->u, a->v);
    }
}

static void vertex(u64 xyz, int with_f, int kick)
{
    Vtx v;
    v.x = (int)(xyz & 0xFFFF); v.y = (int)(xyz >> 16 & 0xFFFF);
    if (with_f) { v.z = (u32)(xyz >> 32) & 0xFFFFFF; v.f = (int)(xyz >> 56); } else { v.z = (u32)(xyz >> 32); v.f = (int)(gs.fog >> 56); }
    v.r = (int)(gs.rgbaq & 255); v.g = (int)(gs.rgbaq >> 8 & 255); v.b = (int)(gs.rgbaq >> 16 & 255); v.a = (int)(gs.rgbaq >> 24 & 255);
    { union { u32 u; float f; } q; q.u = (u32)(gs.rgbaq >> 32); v.q = q.f; }
    { union { u32 u; float f; } s, t; s.u = (u32)gs.st; t.u = (u32)(gs.st >> 32); v.s = s.f; v.t = t.f; }
    v.u = (int)(gs.uv & 0x3FFF); v.v = (int)(gs.uv >> 16 & 0x3FFF);
    u32 type = (u32)gs.prim & 7;
    vq[nv++] = v;
    switch (type) {
    case 0: if (kick) draw_line(&vq[0], &vq[0]), st.prims[0]++; nv = 0; break;   /* point: one pixel */
    case 1: if (nv == 2) { if (kick) draw_line(&vq[0], &vq[1]), st.prims[1]++; nv = 0; } break;
    case 2: if (nv == 2) { if (kick) draw_line(&vq[0], &vq[1]), st.prims[2]++; vq[0] = vq[1]; nv = 1; } break;
    case 3: if (nv == 3) { if (kick) draw_triangle(&vq[0], &vq[1], &vq[2]), st.prims[3]++; nv = 0; } break;
    case 4: if (nv == 3) { if (kick) draw_triangle(&vq[0], &vq[1], &vq[2]), st.prims[4]++; vq[0] = vq[1]; vq[1] = vq[2]; nv = 2; } break;
    case 5: if (nv == 3) { if (kick) draw_triangle(&vq[0], &vq[1], &vq[2]), st.prims[5]++; vq[1] = vq[2]; nv = 2; } break;
    case 6: if (nv == 2) { if (kick) draw_sprite(&vq[0], &vq[1]), st.prims[6]++; nv = 0; } break;
    default: nv = 0; break;
    }
}

/* ---------------------------------------------------------------- register writes */
static void reg(u32 a, u64 v)
{
    st.regs[a & 0xFF]++;
    switch (a) {
    case 0x00: gs.prim = v; nv = 0; break;
    case 0x01: gs.rgbaq = v; break;
    case 0x02: gs.st = v; break;
    case 0x03: gs.uv = v; break;
    case 0x04: vertex(v, 1, 1); break;
    case 0x05: vertex(v, 0, 1); break;
    case 0x0C: vertex(v, 1, 0); break;
    case 0x0D: vertex(v, 0, 0); break;
    case 0x06: case 0x07: gs.c[a - 6].tex0 = v; clut_load(v); break;
    case 0x08: case 0x09: gs.c[a - 8].clamp = v; break;
    case 0x0A: gs.fog = v; break;
    case 0x14: case 0x15: gs.c[a - 0x14].tex1 = v; break;
    case 0x16: case 0x17: {                           /* TEX2: the CLUT fields of TEX0 */
        Ctx *c = &gs.c[a - 0x16];
        u64 m = 0xFFFFFFE003F00000ull;                /* PSM (20-25) and CBP..CLD (37-63) */
        c->tex0 = (c->tex0 & ~m) | (v & m); clut_load(c->tex0); break;
    }
    case 0x18: case 0x19: gs.c[a - 0x18].xyoffset = v; break;
    case 0x1A: gs.prmodecont = v; break;
    case 0x1B: gs.prmode = v; break;
    case 0x1C: gs.texclut = v; break;
    case 0x22: gs.scanmsk = v; break;
    case 0x34: case 0x35: gs.c[a - 0x34].miptbp1 = v; break;
    case 0x36: case 0x37: gs.c[a - 0x36].miptbp2 = v; break;
    case 0x3B: gs.texa = v; break;
    case 0x3D: gs.fogcol = v; break;
    case 0x3F: break;                                 /* TEXFLUSH */
    case 0x40: case 0x41: gs.c[a - 0x40].scissor = v; break;
    case 0x42: case 0x43: gs.c[a - 0x42].alpha = v; break;
    case 0x44: gs.dimx = v; break;
    case 0x45: gs.dthe = v; break;
    case 0x46: gs.colclamp = v; break;
    case 0x47: case 0x48: gs.c[a - 0x47].test = v; break;
    case 0x49: gs.pabe = v; break;
    case 0x4A: case 0x4B: gs.c[a - 0x4A].fba = v; break;
    case 0x4C: case 0x4D: gs.c[a - 0x4C].frame = v; break;
    case 0x4E: case 0x4F: gs.c[a - 0x4E].zbuf = v; break;
    case 0x50: gs.bitbltbuf = v; break;
    case 0x51: gs.trxpos = v; break;
    case 0x52: gs.trxreg = v; break;
    case 0x53: gs.trxdir = v; xfer_start(); break;
    case 0x54: xfer_data(v); break;
    case 0x60: gs.signal = v; break;
    case 0x61: gs.finish = v; break;
    case 0x62: gs.label = v; break;
    default: break;
    }
}

/* ---------------------------------------------------------------- GIF (PATH3) */
static struct { u32 nloop, nreg, flg, ireg; u64 regs; } gif;
static inline u32 q_bits(void) { u32 b; memcpy(&b, &gs.q, 4); return b; }

static void gif_qword(u64 lo, u64 hi)
{
    if (!gif.nloop) {                                 /* a GIFtag */
        gif.nloop = (u32)lo & 0x7FFF;
        gif.flg = (u32)(lo >> 58) & 3; gif.nreg = (u32)(lo >> 60); if (!gif.nreg) gif.nreg = 16;
        gif.regs = hi; gif.ireg = 0;
        if ((lo >> 46 & 1) && gif.flg == 0) reg(0x00, lo >> 47 & 0x7FF);
        return;
    }
    if (gif.flg == 0) {                               /* PACKED: one register per qword */
        u32 r = (u32)(gif.regs >> (4 * gif.ireg)) & 15;
        switch (r) {
        case 0x0: reg(0x00, lo & 0x7FF); break;
        case 0x1: gs.rgbaq = (lo & 255) | (lo >> 32 & 255) << 8 | (hi & 255) << 16 | (hi >> 32 & 255) << 24 | (u64)q_bits() << 32; st.regs[1]++; break;
        case 0x2: { gs.st = lo; u32 qq = (u32)hi; memcpy(&gs.q, &qq, 4); st.regs[2]++; break; }
        case 0x3: gs.uv = (lo & 0x3FFF) | (lo >> 32 & 0x3FFF) << 16; st.regs[3]++; break;
        case 0x4: reg((hi >> 47 & 1) ? 0x0C : 0x04, (lo & 0xFFFF) | (lo >> 32 & 0xFFFF) << 16 | (hi >> 4 & 0xFFFFFF) << 32 | (hi >> 36 & 255) << 56); break;
        case 0x5: reg((hi >> 47 & 1) ? 0x0D : 0x05, (lo & 0xFFFF) | (lo >> 32 & 0xFFFF) << 16 | (hi & 0xFFFFFFFFull) << 32); break;
        case 0xA: gs.fog = (hi >> 36 & 255) << 56; break;
        case 0xE: reg((u32)hi & 0xFF, lo); break;     /* A+D */
        case 0xF: break;                              /* NOP */
        default: reg(r, lo); break;                   /* TEX0/CLAMP/XYZF3/XYZ3 as plain data */
        }
        if (++gif.ireg >= gif.nreg) { gif.ireg = 0; gif.nloop--; }
    } else if (gif.flg == 1) {                        /* REGLIST: two registers per qword */
        u64 d[2] = { lo, hi };
        for (int k = 0; k < 2 && gif.nloop; k++) {
            u32 r = (u32)(gif.regs >> (4 * gif.ireg)) & 15;
            if (r != 0xE && r != 0xF) reg(r, d[k]);
            if (++gif.ireg >= gif.nreg) { gif.ireg = 0; if (--gif.nloop == 0 && k == 0) break; }
        }
    } else {                                          /* IMAGE: two HWREG doublewords per qword */
        xfer_data(lo); xfer_data(hi); gif.nloop--;
    }
}

/* PORT_GSREC=DIR[:FROM[:N]] (profiling and rasterizer regression checks, docs/PORT.md 'Speed'): from sceGsSyncV call FROM
   (default 3960) for N vsyncs (default 360), DIR/state.bin gets the whole GS state (every static of this file that a replay
   reads: local memory, registers, CLUT, transfer and GIF unpacker state) and DIR/stream.bin the inputs in gsreplay's record
   format: 0 transfer, 1 vsync, 2 privileged register write (u32 offset, u64 value), 4 local-to-host read (u32 byte count).
   `gsreplay DIR OUT` then runs the same GS work without the game, deterministically (the game run is not: timing). */
#define STATE_PARTS(X) X(vram) X(gs) X(clut) X(cbp0) X(cbp1) X(xf) X(xr) X(rbuf) X(rn) X(xbuf) X(xn) X(xnib) X(vq) X(nv) X(pix_q) X(gif)
static void rec_put(unsigned type, const void *p, u32 n)
{
    unsigned char t = (unsigned char)type;
    if (fwrite(&t, 1, 1, rec) != 1 || fwrite(&n, 4, 1, rec) != 1 || (n && fwrite(p, 1, n, rec) != n)) { port_log("gs: PORT_GSREC write failed"); exit(2); }
}
size_t gs_state_size(void)
{
    size_t n = 0;
#define SZ(v) n += sizeof v;
    STATE_PARTS(SZ)
    return n;
}
void gs_state_save(void *buf) { unsigned char *b = buf;
#define SV(v) memcpy(b, &v, sizeof v); b += sizeof v;
    STATE_PARTS(SV) }
void gs_state_load(const void *buf) { const unsigned char *b = buf;
#define LD(v) memcpy(&v, b, sizeof v); b += sizeof v;
    STATE_PARTS(LD) }
static void rec_vsync(void)
{
    static int on = -1; static unsigned from = 3960, cnt = 360; static char dir[512];
    if (on < 0) {
        const char *e = getenv("PORT_GSREC"); on = 0;
        if (e) { snprintf(dir, sizeof dir, "%s", e); char *c = strchr(dir, ':'); if (c) { *c = 0; sscanf(c + 1, "%u:%u", &from, &cnt); } on = 1; }
    }
    if (on != 1) return;
    if (rec) {
        rec_put(1, NULL, 0);
        if (port_frames >= rec_end) { fclose(rec); rec = NULL; on = 0; port_log("gs: PORT_GSREC: %u vsyncs recorded in %s", cnt, dir); }
        return;
    }
    if (port_frames != from) return;
    char p[600]; size_t n = gs_state_size(); void *b = malloc(n); gs_state_save(b);
    snprintf(p, sizeof p, "%s/state.bin", dir); FILE *f = fopen(p, "wb");
    if (!f || fwrite(b, 1, n, f) != n || fclose(f)) { port_log("gs: cannot write %s", p); exit(2); }
    free(b);
    snprintf(p, sizeof p, "%s/stream.bin", dir); rec = fopen(p, "wb");
    if (!rec) { port_log("gs: cannot write %s", p); exit(2); }
    rec_end = from + cnt;
    port_log("gs: PORT_GSREC: state at vsync %u written to %s (%zu bytes)", from, dir, n);
}

void gs_gif(u32 addr, u32 qwc)
{
    if (rec) rec_put(0, (const void *)(unsigned long)addr, qwc * 16);
    const u64 *q = (const u64 *)(unsigned long)addr;
    /* a send that starts inside an unfinished PACKED/REGLIST tag: the producer's NLOOP/NREG did not match its data (an IMAGE tag
       continued by the next send is normal: sceGsExecLoadImage sends the tag, then the image). Reported once, with the caller. */
    { static int told; if (gif.nloop && gif.flg != 2 && !told++) {
        port_log("gs: GIF send of %u qwords at 0x%X starts inside an unfinished FLG %u tag (%u loops, register %u of %u left): "
                 "the stream is out of step from here", qwc, addr, gif.flg, gif.nloop, gif.ireg, gif.nreg);
        if (port_gs_backtrace) port_gs_backtrace(); } }
    for (u32 i = 0; i < qwc; i++) gif_qword(q[2 * i], q[2 * i + 1]);
}

/* ---------------------------------------------------------------- privileged registers and the display */
/* PMODE..BGCOLOR (0x0000-0x00E0) at their offset >> 4; CSR, IMR, BUSDIR, SIGLBLID (0x1000-0x1080) from slot 0x80 (they used
   to share slots 0..8 with PMODE..DISPLAY1: a CSR write cleared PMODE; the game never wrote them, a dump replay does) */
static u32 priv_slot(u32 reg_) { return reg_ < 0x1000 ? (reg_ >> 4) & 0x7F : 0x80 | ((reg_ >> 4) & 0x7F); }
void gs_priv_write(u32 reg_, u64 v)
{
    if (rec) { unsigned char b[12]; memcpy(b, &reg_, 4); memcpy(b + 4, &v, 8); rec_put(2, b, 12); }
    gs.priv[priv_slot(reg_)] = v;
}
u64 gs_priv_read(u32 reg_) { return gs.priv[priv_slot(reg_)]; }
u32 *gs_vram(void) { return vram; }               /* the 4 MB local memory, hardware-addressed (scripts/check1.py loads a dump's) */

static int circuit(int n, u32 *out, int *w, int *h)   /* n: 1 or 2 */
{
    u64 fb = gs.priv[n == 1 ? 7 : 9], disp = gs.priv[n == 1 ? 8 : 10];
    u32 fbp = (u32)fb & 0x1FF, fbw = (u32)(fb >> 9) & 63, psm = (u32)(fb >> 15) & 31, dbx = (u32)(fb >> 32) & 0x7FF, dby = (u32)(fb >> 43) & 0x7FF;
    u32 magh = (u32)(disp >> 23) & 15, magv = (u32)(disp >> 27) & 3, dw = (u32)(disp >> 32) & 0xFFF, dh = (u32)(disp >> 44) & 0x7FF;
    int W = (int)((dw + 1) / (magh + 1)), H = (int)((dh + 1) / (magv + 1));
    if (W > 1024) W = 1024;
    if (H > 1024) H = 1024;
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
        u32 v = px_read(psm, fbp * 32, fbw, dbx + (u32)x, dby + (u32)y), c;
        if (psm == CT16 || psm == CT16S) c = ((v & 31) << 3) | ((v >> 5 & 31) << 11) | ((v >> 10 & 31) << 19) | ((v & 0x8000) ? 0xFF000000u : 0);
        else c = v;
        out[y * W + x] = c;
    }
    *w = W; *h = H;
    return 1;
}

int gs_display(u32 *rgba, int *w, int *h)
{
    u64 pmode = gs.priv[0];
    int en1 = (int)(pmode & 1), en2 = (int)(pmode >> 1 & 1);
    if (!en1 && !en2) return 0;
    if (en1 && en2) {                                 /* merge: circuit 1 over circuit 2 (ALP when MMOD, else circuit 1's alpha) */
        static u32 b[1024 * 1024];
        int w2, h2; circuit(2, b, &w2, &h2); circuit(1, rgba, w, h);
        int mmod = (int)(pmode >> 5 & 1), alp = (int)(pmode >> 8 & 255);
        for (int i = 0; i < *w * *h && i < w2 * h2; i++) {
            int al = mmod ? alp : (int)(rgba[i] >> 24), o = 0;
            for (int k = 0; k < 24; k += 8) o |= clamp255(((int)(rgba[i] >> k & 255) * al + (int)(b[i] >> k & 255) * (255 - al)) / 255) << k;
            rgba[i] = (u32)o | 0xFF000000u;
        }
        return 1;
    }
    return circuit(en1 ? 1 : 2, rgba, w, h);
}

/* ---------------------------------------------------------------- PNG (8-bit RGB, stored deflate blocks) */
static u32 crc_tab[256];
static u32 crc32b(u32 c, const u8 *p, size_t n)
{
    if (!crc_tab[1]) for (u32 i = 0; i < 256; i++) { u32 x = i; for (int k = 0; k < 8; k++) x = (x & 1) ? 0xEDB88320u ^ (x >> 1) : x >> 1; crc_tab[i] = x; }
    c = ~c; while (n--) c = crc_tab[(c ^ *p++) & 255] ^ (c >> 8); return ~c;
}
static void be32(u8 *p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }
static void chunk(FILE *f, const char *type, const u8 *data, u32 n)
{
    u8 h[8]; be32(h, n); memcpy(h + 4, type, 4); fwrite(h, 1, 8, f); if (n) fwrite(data, 1, n, f);
    u32 c = crc32b(0, (const u8 *)type, 4); c = crc32b(c, data, n); be32(h, c); fwrite(h, 1, 4, f);
}
int gs_png_write(const char *path, const u32 *rgba, int w, int h)
{
    size_t raw = (size_t)h * (size_t)(1 + 3 * w), nblk = (raw + 65534) / 65535;
    u8 *z = malloc(2 + raw + 5 * nblk + 4), *r = malloc(raw);
    if (!z || !r) return -1;
    for (int y = 0; y < h; y++) {
        u8 *row = r + (size_t)y * (size_t)(1 + 3 * w); row[0] = 0;
        for (int x = 0; x < w; x++) { u32 c = rgba[y * w + x]; row[1 + 3 * x] = (u8)c; row[2 + 3 * x] = (u8)(c >> 8); row[3 + 3 * x] = (u8)(c >> 16); }
    }
    size_t o = 0; z[o++] = 0x78; z[o++] = 0x01;
    u32 s1 = 1, s2 = 0;
    for (size_t i = 0; i < raw; i++) { s1 = (s1 + r[i]) % 65521; s2 = (s2 + s1) % 65521; }
    for (size_t p = 0; p < raw; p += 65535) {
        size_t n = raw - p < 65535 ? raw - p : 65535;
        z[o++] = p + n == raw; z[o++] = (u8)n; z[o++] = (u8)(n >> 8); z[o++] = (u8)~n; z[o++] = (u8)(~n >> 8);
        memcpy(z + o, r + p, n); o += n;
    }
    be32(z + o, s2 << 16 | s1); o += 4;
    FILE *f = fopen(path, "wb");
    if (!f) { free(z); free(r); return -1; }
    static const u8 sig[8] = { 0x89, 'P', 'N', 'G', 13, 10, 26, 10 };
    u8 ihdr[13]; be32(ihdr, (u32)w); be32(ihdr + 4, (u32)h); ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = ihdr[11] = ihdr[12] = 0;
    fwrite(sig, 1, 8, f); chunk(f, "IHDR", ihdr, 13); chunk(f, "IDAT", z, (u32)o); chunk(f, "IEND", NULL, 0);
    free(z); free(r);
    return fclose(f);
}

static struct { unsigned frame; const char *path; } pngs[64];
static int npngs;
void gs_png_at(unsigned frame, const char *path) { if (npngs < 64) { pngs[npngs].frame = frame; pngs[npngs].path = path; npngs++; } }

void gs_vsync(void)
{
    st.frames++;
    rec_vsync();
    {   /* GS_VRAM_AT=N:PATH (debugging, check 1): the 4 MB local memory at sceGsSyncV call N, in GS address order */
        static int vat = -2; static unsigned vframe; static char vpath[512];
        if (vat == -2) { const char *e = getenv("GS_VRAM_AT"); vat = -1; if (e && sscanf(e, "%u:%511s", &vframe, vpath) == 2) vat = 1; }
        if (vat == 1 && port_frames == vframe) {
            FILE *f = fopen(vpath, "wb");
            if (!f || fwrite(vram, 1, 4 << 20, f) != 4 << 20) port_log("gs: cannot write %s", vpath); else port_log("gs: frame %u local memory written to %s", port_frames, vpath);
            if (f) fclose(f);
        }
    }
    for (int i = 0; i < npngs; i++) if (pngs[i].frame == port_frames) {
        static u32 img[1024 * 1024]; int w = 0, h = 0;
        if (!gs_display(img, &w, &h)) { port_log("gs: frame %u: display off (PMODE 0x%llX), no PNG", port_frames, gs.priv[0]); continue; }
        if (gs_png_write(pngs[i].path, img, w, h)) port_log("gs: cannot write %s", pngs[i].path);
        else port_log("gs: frame %u (%dx%d, DISPFB2 0x%llX DISPLAY2 0x%llX PMODE 0x%llX) written to %s", port_frames, w, h,
                      gs.priv[9], gs.priv[10], gs.priv[0], pngs[i].path);
    }
}

void gs_report(void)
{
    port_log("gs: %u pixels; primitives point %u line %u strip %u tri %u tristrip %u fan %u sprite %u (textured %u); "
             "host-to-local %u, local-to-local %u, local-to-host %u; unsupported texture formats %u",
             st.pixels, st.prims[0], st.prims[1], st.prims[2], st.prims[3], st.prims[4], st.prims[5], st.prims[6], st.sprites_tex,
             st.xfer_in, st.xfer_ll, st.xfer_out, st.unsup_psm);
}
