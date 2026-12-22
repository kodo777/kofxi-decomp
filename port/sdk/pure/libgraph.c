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
