/* NON-MATCHING best attempt: best 88.6% (unchanged): parked phase 2026-12-11 (3 tries): separate per-byte globals g_9b9e11..g_9b9e50 instead of the S9b9e10 struct 88.7% (stores no longer pinned by aliasing, so the store order goes off source order; not closer); volatile view of the c[1]==0 test 88.6% (no change); flag as unsigned char declared after m 87.4% (extra andi, worse). With the struct, the store order matches the target exactly because aliasing to one global chains the stores. The remaining difference is the order of the loads before colouring: target lbu c[0], c[12] (s4), c[1], c[3]; ours c[1] first. That breaks the 'tie keeps source order' part of the rule, since c[1] should not outrank c[0]. Suspect c[1] keeps an earlier position from the c[1]==0 test block, or the register-full 'frees most registers' rule applies (about 25 live byte values). Flag s0 vs s2 is a colouring knock-on. Not tried: copies through a struct-typed local for c/b, splitting the copy block into two blocks */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define snd_playSe13eFullVolume FUN_0014e130_shared_h
#define result_commitRecordStub FUN_001502a0_shared_h
#define hud_drawEntryPrompts FUN_00174c70_shared_h
#define hud_updateCredits FUN_001755e0_shared_h
#define scene_requestId06 FUN_00175e70_shared_h
#define scene_NameEntryStepSides FUN_0017c2b0_shared_h
#define pad_getScene06RequestStub FUN_0019f6c0_shared_h
#define pad_getCoinEventStub FUN_0019f710_shared_h
#include "symbols.h"
#include "port.h"
#undef snd_playSe13eFullVolume
#undef result_commitRecordStub
#undef hud_drawEntryPrompts
#undef hud_updateCredits
#undef scene_requestId06
#undef scene_NameEntryStepSides
#undef pad_getScene06RequestStub
#undef pad_getCoinEventStub

extern unsigned char g_9bdad0;
extern unsigned char g_9bdac8;
typedef struct {
    unsigned char b[9];
    unsigned char pad;
    unsigned short h1a, h1c;
    unsigned char b1e, b1f;
    short t[16];
    unsigned char c[17];
} S9b9e10;
extern S9b9e10 g_9b9e10;
extern void FUN_0019f6f0(void *p);
extern void FUN_0019f700(void *p);
extern int pad_getCoinEventStub(void);
extern int pad_getScene06RequestStub(void);
extern void snd_playSe13eFullVolume(void);
extern void result_commitRecordStub(int a);
extern void scene_NameEntryStepSides(void);
extern void hud_drawEntryPrompts(void *a, void *b);
extern void hud_updateCredits(void *a, void *b);
extern void scene_requestId06(void);

/* FUN_00174750 0x174750, 1264 bytes */
void FUN_00174750(void)
{
    unsigned char c[32];
    unsigned char b[48];
    int s2 = 0;
    int s3;
    int i;
    short *d, *sp;
    unsigned char m = g_gameMode;

    /* c and b are never written: FUN_0019f6f0/FUN_0019f700 are empty arcade I/O stubs, so the original copies stack leftovers
       into g_9b9e10. The PS2's bytes, read back from g_9b9e10 in both PCSX2 snapshots (main menu, Practice; identical):
       config/port_uninit.tsv */
    PORT_UNINIT_MEM(for (i = 0; i < 32; i++) c[i] = 0; for (i = 0; i < 48; i++) b[i] = 0;
                    c[0] = 0x08; c[1] = 0x57; c[2] = 0x40; c[16] = 0xD0; b[16] = 0x04; b[17] = 0x57; b[18] = 0x40; b[32] = 1;)

    if (m != 1 && m != 3 && m != 5 && m != 8 && m != 7 && m != 10 && g_9e9478 == 0) {
    if (m == 6)
        s2 = 1;
    if (s2 == 0) {
        FUN_0019f6f0(c);
        FUN_0019f700(b);
        g_9bdad0 = 0;
        g_9b9e58 = pad_getCoinEventStub();
        if (g_9b9e58 == 1) {
            snd_playSe13eFullVolume();
        } else if (g_9b9e58 == 2) {
            snd_playSe13eFullVolume();
        }
        if ((unsigned)(g_9b9e58 - 1) < 2) {
            if (c[1] == 0) {
                g_9bdad0 |= 3;
            } else {
                unsigned char k;
                for (k = 0; k < g_9bdaa0; k++) {
                    if (*(unsigned short *)(b + 16 + k * 8 + 4) != *(unsigned short *)((char *)&g_9b9e10 + k * 8 + 0x14))
                        g_9bdad0 |= (1 << k);
                }
            }
        }
        if (g_9bdad8 & 3) {
            if (g_9bdad0 != 0) {
                if ((g_sceneId & 0xff00) != 0x300)
                    g_9bdac8 = g_9bdad0;
                else
                    g_9bdac8 = 0;
            }
        }
        sp = (short *)(b + 16);
        g_9b9e10.c[0] = c[0];
        g_9b9e10.c[1] = c[1];
        g_9b9e10.c[3] = c[3];
        g_9b9e10.c[12] = c[12];
        g_9b9e10.c[2] = c[2];
        g_9b9e10.c[6] = c[6];
        g_9b9e10.c[7] = c[7];
        g_9b9e10.c[15] = c[15];
        g_9b9e10.c[8] = c[8];
        g_9b9e10.c[16] = c[16];
        g_9b9e10.b[0] = b[0];
        g_9b9e10.c[4] = c[4];
        g_9b9e10.c[5] = c[5];
        g_9b9e10.c[9] = c[9];
        g_9b9e10.c[10] = c[10];
        g_9b9e10.c[11] = c[11];
        g_9b9e10.b[1] = b[1];
        g_9b9e10.b[2] = b[2];
        g_9b9e10.b[3] = b[3];
        g_9b9e10.b[4] = b[4];
        g_9b9e10.b[5] = b[5];
        g_9b9e10.b[6] = b[6];
        g_9b9e10.b[7] = b[7];
        g_9b9e10.c[13] = c[13];
        g_9b9e10.c[14] = c[14];
        g_9b9e10.b[8] = b[8];
        g_9b9e10.h1a = *(unsigned short *)&b[10];
        g_9b9e10.h1c = *(unsigned short *)&b[12];
        g_9b9e10.b1e = b[14];
        g_9b9e10.b1f = b[15];
        {
            d = g_9b9e10.t;
            i = 8;
            do {
                i--;
                d[0] = sp[0];
                d[1] = sp[1];
                sp += 2;
                d += 2;
            } while (i > 0);
        }
    }
    if (pad_getScene06RequestStub() == 0) {
        s3 = 0;
        {
            unsigned char j;
            for (j = 0; j < g_9bdaa0; j++)
                if (g_9bda58[j] & 3)
                    s3 = (s3 + 1) & 0xff;
        }
        {
            unsigned char n;
            for (n = 0; n < g_9bdaa0; n++) {
                unsigned char *p = &g_9bda58[n];
                if (*p & 4) {
                    result_commitRecordStub(3);
                    *p &= 0xfb;
                }
                if (*p & 8) {
                    result_commitRecordStub(4);
                    *p &= 0xf7;
                }
            }
        }
        if (s3 != 0)
            scene_NameEntryStepSides();
        else if (s2 == 0)
            hud_drawEntryPrompts(c, b);
        hud_updateCredits(c, b);
    } else {
        scene_requestId06();
    }
    }
}
