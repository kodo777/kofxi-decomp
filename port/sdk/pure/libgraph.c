/* libgraph functions with no hardware access (GS packet builders), written in portable C: the port compiles this file as host
   code, and scripts/mipsdiff checks each function against the original library code by compiling it with CodeWarrior
   (`mipsdiff.py check pure_libgraph --src port/sdk/pure/libgraph.c`; docs/PORT.md 'Verifying host versions').
   Parameters are int as the game's prototypes declare them (one i686 stack slot each); the narrowing the MIPS does is explicit.
   No plain `long` (64-bit on the EE, 32-bit here), no host headers. */
typedef unsigned long long u64;
typedef long long s64;

/* sceGsSetDefClear(cp, ztest, x, y, w, h, r, g, b, a, z) (0x102280): a sprite over (x, y, w, h) in the given colour and depth,
   with depth testing off for the draw and TEST restored to `ztest` afterwards: TEST, PRIM, RGBAQ (Q = 1.0), XYZ2, XYZ2, TEST as
   address/data pairs (12 doublewords). Returns 6. */
int FUN_00102280(void *cp_, int ztest, int x, int y, int w, int h, int r, int g, int b, int a, int z)
{
    u64 *cp = (u64 *)cp_;
    s64 xs = (short)x, ys = (short)y, ws = (short)w, hs = (short)h;
    u64 zz = (u64)(unsigned int)z << 32;
    u64 rgbaq = (u64)(r & 0xFF) | (u64)(g & 0xFF) << 8 | (u64)(b & 0xFF) << 16 | (u64)(a & 0xFF) << 24 | (u64)0x3F800000 << 32;
    u64 xyz0 = (u64)(s64)(int)(xs << 4) | (u64)(s64)(int)(ys << 4) << 16 | zz;
    u64 xyz1 = (u64)(s64)(int)((xs + ws) << 4) | (u64)(s64)(int)((ys + hs) << 4) << 16 | zz;
    int zt = (short)ztest;

    cp[0] = 0x30000;            /* ZTE on, ZTST always */
    cp[1] = 0x48;               /* TEST_2 */
    cp[2] = 0x206;              /* PRIM: sprite */
    cp[3] = 0;
    cp[4] = rgbaq;
    cp[5] = 1;
    cp[6] = xyz0;
    cp[7] = 5;
    cp[8] = xyz1;
    cp[9] = 5;
    cp[10] = zt ? (u64)(s64)(int)((zt & 3) << 17) | 0x10000 : 0x30000;
    cp[11] = 0x48;
    return 6;
}

/* sceGsSetDefStoreImage(sp, sbp, sbw, spsm, x, y, w, h) (0x1016B0): the 7-qword packet sceGsExecStoreImage sends to read a
   rectangle of GS local memory back (local to host). Qword 0 is VIF1 code: NOP, MSKPATH3 (mask PATH3), FLUSHA, DIRECT 6; then
   an A+D GIFtag (NLOOP 5, EOP) and BITBLTBUF (source side), TRXPOS (source corner), TRXREG, FINISH, TRXDIR 1 as data/address
   pairs. sbp, spsm, x, w and h are narrowed to short and sign-extended; sbw and y are shifted as full words. Returns 7. */
int FUN_001016b0(void *sp_, int sbp, int sbw, int spsm, int x, int y, int w, int h)
{
    unsigned int *vif = (unsigned int *)sp_;
    u64 *sp = (u64 *)sp_;

    vif[0] = 0;                 /* NOP */
    vif[1] = 0x06008000;        /* MSKPATH3: mask PATH3 */
    vif[2] = 0x13000000;        /* FLUSHA */
    vif[3] = 0x50000006;        /* DIRECT, 6 qwords */
    sp[2] = (u64)1 << 60 | 0x8000 | 5;   /* GIFtag: NREG 1, EOP, NLOOP 5 */
    sp[3] = 0x0E;               /* A+D */
    sp[4] = (u64)(s64)(short)sbp | (u64)(s64)(int)((unsigned int)sbw << 16) | (u64)((s64)(short)spsm << 24);
    sp[5] = 0x50;               /* BITBLTBUF */
    sp[6] = (u64)(s64)(short)x | (u64)(s64)(int)((unsigned int)y << 16);
    sp[7] = 0x51;               /* TRXPOS */
    sp[8] = (u64)(s64)(short)w | (u64)((s64)(short)h << 32);
    sp[9] = 0x52;               /* TRXREG */
    sp[10] = 0;
    sp[11] = 0x61;              /* FINISH */
    sp[12] = 1;                 /* local to host */
    sp[13] = 0x53;              /* TRXDIR */
    return 7;
}

extern void FUN_0010f948(const char *fmt, ...);   /* scePrintf */

/* sceGsSetDefLoadImage(lp, dbp, dbw, dpsm, x, y, w, h) (0x1014C8): the 6-qword packet sceGsExecLoadImage sends before the image
   data (host to local): an A+D GIFtag (NLOOP 4, NREG 1), BITBLTBUF (destination side), TRXPOS (destination corner), TRXREG,
   TRXDIR 0, then an IMAGE-mode GIFtag (EOP) for the data, NLOOP = the image size in qwords. Every argument is narrowed to short
   and sign-extended. The size: w * h (32-bit product) shifted by the pixel format: >> 2 for PSMCT32 / PSMZ32, * 3 >> 4 for PSMCT24 /
   PSMZ24, >> 3 for PSMCT16 / PSMCT16S / PSMZ16 / PSMZ16S, >> 4 for PSMT8 / PSMT8H, >> 5 for PSMT4 / PSMT4HL / PSMT4HH, 0 for any other
   format. Above 32767 qwords: a message and 0 (nothing written). Otherwise returns 6; qword 5's upper half is zero. */
int FUN_001014c8(void *lp_, int dbp, int dbw, int dpsm, int x, int y, int w, int h)
{
    u64 *lp = (u64 *)lp_;
    s64 sdbp = (short)dbp, sdbw = (short)dbw, sdpsm = (short)dpsm, sx = (short)x, sy = (short)y, sw = (short)w, sh = (short)h;
    int p = (int)sw * (int)sh;   /* mult: the low 32 bits */
    int qwc;

    switch ((unsigned int)sdpsm < 59 ? (int)sdpsm : -1) {
    case 0: case 48: qwc = p >> 2; break;                     /* PSMCT32, PSMZ32 */
    case 1: case 49: qwc = (p * 3) >> 4; break;               /* PSMCT24, PSMZ24 (3 * p in 32 bits) */
    case 2: case 10: case 50: case 58: qwc = p >> 3; break;   /* PSMCT16, PSMCT16S, PSMZ16, PSMZ16S */
    case 19: case 27: qwc = p >> 4; break;                    /* PSMT8, PSMT8H */
    case 20: case 36: case 44: qwc = p >> 5; break;           /* PSMT4, PSMT4HL, PSMT4HH */
    default: qwc = 0; break;
    }
    if (qwc > 32767) {
        FUN_0010f948("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    lp[0] = (u64)1 << 60 | 4;                                 /* GIFtag: NREG 1, NLOOP 4 */
    lp[1] = 0x0E;                                             /* A+D */
    lp[2] = (u64)((s64)((u64)sdbp << 48) >> 16) | (u64)sdbw << 48 | (u64)sdpsm << 56;
    lp[3] = 0x50;                                             /* BITBLTBUF */
    lp[4] = (u64)((s64)((u64)sx << 48) >> 16) | (u64)sy << 48;
    lp[5] = 0x51;                                             /* TRXPOS */
    lp[6] = (u64)sw | (u64)((s64)((u64)sh << 48) >> 16);
    lp[7] = 0x52;                                             /* TRXREG */
    lp[8] = 0;                                                /* host to local */
    lp[9] = 0x53;                                             /* TRXDIR */
    lp[10] = (u64)(qwc & 0x7FFF) | 0x8000 | (u64)1 << 59;     /* GIFtag: EOP, FLG IMAGE, NLOOP qwc */
    lp[11] = 0;
    return 6;
}

extern void FUN_00100860(void *disp);              /* sceGsPutDispEnv */
extern int FUN_00100cd8(void *giftag);             /* sceGsPutDrawEnv */

/* sceGsSwapDBuff(db, id) (0x101058): shows buffer id & 1 (sceGsPutDispEnv of the 40-byte display env at db + 40 * (id & 1)) and
   sends the other buffer's draw environment (sceGsPutDrawEnv of the GIF packet at db + 320 for odd id, db + 80 for even id);
   returns sceGsPutDrawEnv's result. */
int FUN_00101058(void *db_, int id)
{
    char *db = (char *)db_;
    int odd = id & 1;
    FUN_00100860(db + odd * 40);
    return FUN_00100cd8(odd ? db + 320 : db + 80);
}

extern int FUN_00100920(int psm, int w, int h);     /* frame buffer size in 2 KB pages (port/sdk/graph.c) */

/* sceGsSetDefDrawEnv(env, psm, w, h, ztest, zpsm) (0x1009E8): FRAME_1, ZBUF_1, XYOFFSET_1, SCISSOR_1, PRMODECONT, COLCLAMP, DTHE,
   TEST_1 as data/address pairs (the context-1 twin of 0x1020A0, which differs: FBW here is rounded up, (w + 63) >> 6). The Z
   buffer starts after the frame buffer (0x100920's page count, sign-extended from 16 bits); ZMSK is set when ztest is 0.
   PRMODECONT, COLCLAMP and DTHE keep their other bits (read-modify-write); DTHE is on for the 16-bit formats (psm & 2).
   Returns 8 (qwords). */
int FUN_001009e8(void *env_, int psm, int w, int h, int ztest, int zpsm)
{
    u64 *e = (u64 *)env_;
    int p = (short)psm, ww = (short)w, hh = (short)h, zt = (short)ztest, zp = (short)zpsm;

    e[0] = (u64)(((ww + 63) >> 6) & 0x3F) << 16 | (u64)(p & 0xF) << 24;
    e[1] = 0x4C;                /* FRAME_1 */
    e[3] = 0x4E;                /* ZBUF_1 */
    e[2] = (u64)(s64)(short)FUN_00100920(p, ww, hh) | (u64)(zp & 0xF) << 24 | (zt ? 0 : (u64)1 << 32);
    e[4] = (u64)(2048 - (s64)(short)(ww >> 1)) << 4 | (u64)(2048 - (s64)(short)(hh >> 1)) << 36;
    e[5] = 0x18;                /* XYOFFSET_1 */
    e[6] = (u64)(s64)(ww - 1) << 16 | (u64)(s64)(hh - 1) << 48;
    e[7] = 0x40;                /* SCISSOR_1 */
    e[8] |= 1;  e[9] = 0x1A;    /* PRMODECONT */
    e[10] |= 1; e[11] = 0x46;   /* COLCLAMP */
    e[12] = (p & 2) ? e[12] | 1 : e[12] & ~(u64)1;
    e[13] = 0x45;               /* DTHE */
    e[14] = zt ? (u64)((zt & 3) << 17) | 0x10000 : 0x30000;
    e[15] = 0x47;               /* TEST_1 */
    return 8;
}

/* sceGsSetDefClear(cp, ztest, x, y, w, h, r, g, b, a, z) (0x100BD0): the context-1 twin of 0x102280 (TEST_1, PRIM without
   CTXT): TEST, PRIM sprite, RGBAQ (Q = 1.0), XYZ2, XYZ2, TEST restored to `ztest`, 12 doublewords. Returns 6. */
int FUN_00100bd0(void *cp_, int ztest, int x, int y, int w, int h, int r, int g, int b, int a, int z)
{
    u64 *cp = (u64 *)cp_;
    s64 xs = (short)x, ys = (short)y, ws = (short)w, hs = (short)h;
    u64 zz = (u64)(unsigned int)z << 32;
    u64 rgbaq = (u64)(r & 0xFF) | (u64)(g & 0xFF) << 8 | (u64)(b & 0xFF) << 16 | (u64)(a & 0xFF) << 24 | (u64)0x3F800000 << 32;
    int zt = (short)ztest;

    cp[0] = 0x30000;            /* ZTE on, ZTST always */
    cp[1] = 0x47;               /* TEST_1 */
    cp[2] = 6;                  /* PRIM: sprite */
    cp[3] = 0;
    cp[4] = rgbaq;
    cp[5] = 1;
    cp[6] = (u64)(s64)(int)(xs << 4) | (u64)(s64)(int)(ys << 4) << 16 | zz;
    cp[7] = 5;
    cp[8] = (u64)(s64)(int)((xs + ws) << 4) | (u64)(s64)(int)((ys + hs) << 4) << 16 | zz;
    cp[9] = 5;
    cp[10] = zt ? (u64)(s64)(int)((zt & 3) << 17) | 0x10000 : 0x30000;
    cp[11] = 0x47;
    return 6;
}

/* sceGsSetDefAlphaEnv(ap, pabe) (0x101468): ALPHA_1 (Cs - Cd) * As + Cd, PABE (pabe, sign-extended from 16 bits), TEXA
   (TA0 0x7F, AEM, TA1 0x81) and FBA_1 0 as data/address pairs. Returns 4. */
int FUN_00101468(void *ap_, int pabe)
{
    u64 *ap = (u64 *)ap_;
    ap[0] = 0x44;  ap[1] = 0x42;
    ap[2] = (u64)(s64)(short)pabe;  ap[3] = 0x49;
    ap[4] = (u64)0x81 << 32 | 0x807F;  ap[5] = 0x3B;
    ap[6] = 0;  ap[7] = 0x4A;
    return 4;
}

extern void *FUN_001003c0(void);                   /* sceGsGetGParam: short inter, omode, ffmode at 0, 2, 4 */
extern int FUN_00100438(void);                     /* the ROM date check of the DTV modes (traps in the port) */
extern int FUN_001004d8(int omode, int *x, int *y, int *a, int *b);   /* syscall 128: DTV H-sync offsets (traps) */

/* sceGsSetDefDispEnv(disp, psm, w, h, dx, dy) (0x1004E8): PMODE 0x66, SMODE2 (2 progressive, 3 field / 1 frame interlaced),
   DISPFB (FBW rounded up, PSM), DISPLAY and BGCOLOR 0 for the display environment. DISPLAY: NTSC (omode 2) and PAL (3) take
   MAGH = (w + 2559) / w - 1, DW = MAGH' * w - 1, DX = dx * MAGH' + 636 / 656, DY = dy + 50 / 72 interlaced or 25 / 36 not, DH =
   h - 1, doubled (2h - 1) for interlaced frame mode; DTV 480p (omode 0x50) MAGH 0 (bit 23 set: MAGH 1), DW 2w - 1, DX
   (720 - w) / 2 * 2 + 2 dx + 232, DY dy + 35; any other mode prints a message and leaves DISPLAY alone. The four offsets the
   DTV modes get from syscall 128 are 0 for NTSC/PAL. GParam is read where the original reads it (between the stores). */
void FUN_001004e8(void *disp_, int psm, int w, int h, int dx, int dy)
{
    u64 *d = (u64 *)disp_;
    int p = (short)psm, ww = (short)w, hh = (short)h, x = (short)dx, y = (short)dy;
    volatile short *g = (volatile short *)FUN_001003c0();
    int t[4], mode, inter0, q;
    unsigned int om = (unsigned short)g[1];

    if (om - 2 < 2) t[0] = t[1] = t[2] = t[3] = 0;
    else if (FUN_00100438()) { FUN_001004d8(g[1], &t[0], &t[1], &t[2], &t[3]); om = (unsigned short)g[1]; }
    else { om = (unsigned short)g[1]; t[0] = t[1] = t[2] = t[3] = 0; }
    inter0 = g[0];
    d[0] = 102;                                       /* PMODE */
    d[1] = g[0] == 0 ? 2 : g[2] != 0 ? 3 : 1;         /* SMODE2 */
    d[2] = (u64)(((ww + 63) >> 6) & 0x3F) << 9 | (u64)(p & 0xF) << 15;   /* DISPFB */
    mode = (short)om;
    if (mode == 2 || mode == 3) {
        int ox = mode == 2 ? 636 : 656, oy, dh;
        q = (ww + 2559) / ww;
        if (inter0 == 1) { oy = mode == 2 ? 50 : 72; dh = g[2] != 0 ? hh * 2 - 1 : hh - 1; }
        else { oy = mode == 2 ? 25 : 36; dh = hh - 1; }
        d[3] = (u64)(s64)(q - 1) << 23 | (u64)(s64)(q * ww - 1) << 32 | (u64)(s64)dh << 44
             | (u64)((x * q + t[0] + ox) & 0xFFF) | (u64)((y + t[1] + oy) & 0xFFF) << 12;
    } else if (mode == 80) {
        d[3] = (u64)(s64)(hh - 1) << 44 | (u64)(s64)(2 * ww - 1) << 32 | (u64)1 << 23
             | (u64)(((720 - ww) / 2 * 2 + t[0] + 2 * x + 232) & 0xFFF) | (u64)((y + t[1] + 35) & 0xFFF) << 12;
    } else {
        FUN_0010f948("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n", mode);
    }
    d[4] = 0;                                         /* BGCOLOR */
}

/* sceGsSetDefDBuff(db, psm, w, h, ztest, zpsm, clear) (0x100DC0): two display environments (db, db + 40) and two draw
   environments (db + 96, db + 336, each after its GIF tag at db + 80 / db + 320: NREG 1 A+D, EOP, NLOOP 8, or 14 with the clear
   sprites at db + 224 / db + 464, centred at (2048 - w / 2, 2048 - h / 2)). Unless the mode is field-interlaced (inter 1,
   ffmode 0), the second display buffer and the first draw buffer start after the first frame buffer: FBP = pages / 2 in
   DISPFB of disp[1] (db + 56) and in FRAME_1 of draw[0] (db + 96). */
void FUN_00100dc0(void *db_, int psm, int w, int h, int ztest, int zpsm, int clear)
{
    char *db = (char *)db_;
    int p = (short)psm, ww = (short)w, hh = (short)h, zt = (short)ztest, zp = (short)zpsm, cl = (short)clear;
    short *g = (short *)FUN_001003c0();
    u64 tag = (u64)1 << 60 | 0x8000 | (cl ? 14 : 8);
    int pages;

    FUN_001004e8(db, p, ww, hh, 0, 0);
    FUN_001004e8(db + 40, p, ww, hh, 0, 0);
    FUN_001009e8(db + 96, p, ww, hh, zt, zp);
    FUN_001009e8(db + 336, p, ww, hh, zt, zp);
    if (cl) {
        int x = 2048 - (ww >> 1), y = 2048 - (hh >> 1);
        FUN_00100bd0(db + 224, zt, x, y, ww, hh, 0, 0, 0, 0, 0);
        FUN_00100bd0(db + 464, zt, x, y, ww, hh, 0, 0, 0, 0, 0);
    }
    ((u64 *)(db + 80))[0] = tag;  ((u64 *)(db + 80))[1] = 0x0E;
    ((u64 *)(db + 320))[0] = tag; ((u64 *)(db + 320))[1] = 0x0E;
    pages = FUN_00100920(p, ww, hh);
    if ((g[0] == 1 && g[2] == 1) || g[0] == 0) {
        int f = pages >> 1;
        u64 *dispfb = (u64 *)(db + 56), *frame = (u64 *)(db + 96);
        *dispfb = (*dispfb & ~(u64)0x1FF) | (u64)(f & 0x1FF);
        *frame = (*frame & ~(u64)0x1FF) | (u64)(f & 0x1FF);
    }
}

extern void FUN_0010cee0(int mode);                /* FlushCache */
extern int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */

/* The game's two blend-mode switches (0x1A77F0 and 0x1A79B0, game code outside every game unit: called by
   gfx_setInterlaceMode/gfx_setProgressiveMode and stage_drawBlendedMeshes; names to confirm). Both rebuild the static packet at
   0x1BF31C0: a GIF tag (NLOOP 4, EOP, NREG 1, A+D) and sceGsSetDefAlphaEnv's four registers, then rewrite them field by field
   (the original's bitfield stores: ALPHA A = Cs, B = Cd or 0, C = As, D = Cd, FIX 0; PABE 0; TEXA TA0 0, AEM 0, TA1 0x80;
   FBA 0), flush the cache, send the packet with sceGsPutDrawEnv and wait with sceGsSyncPath(0, 0). Every byte of the five
   qwords is written before the send, so the packet does not depend on what was there. */
static void blend_packet(unsigned int b)
{
    u64 *P = (u64 *)0x1BF31C0;
    P[0] = 0; P[1] = 0;
    P[0] = (u64)1 << 60 | 0x8000 | 4;             /* GIF tag: NREG 1, EOP, NLOOP 4 */
    P[1] = 0x0E;                                  /* A+D */
    FUN_00101468(P + 2, 1);
    P[2] = (P[2] & ~(u64)0xFF000000FF) | (u64)(b << 2 | 0x40);   /* ALPHA_1: A 0, B b, C 0, D 1; FIX 0 */
    P[4] &= ~(u64)1;                              /* PABE 0 */
    P[6] = (P[6] & ~(u64)0xFF000080FF) | (u64)0x80 << 32;   /* TEXA: TA0 0, AEM 0, TA1 0x80 */
    P[8] &= ~(u64)1;                              /* FBA_1 0 */
    FUN_0010cee0(0);
    FUN_00100cd8(P);
    FUN_00101150(0, 0);
}
/* (0x1A77F0): normal alpha blending, (Cs - Cd) * As + Cd */
void FUN_001a77f0(void) { blend_packet(1); }
/* (0x1A79B0): additive blending, Cs * As + Cd */
void FUN_001a79b0(void) { blend_packet(2); }
