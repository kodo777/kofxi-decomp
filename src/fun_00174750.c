/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9e9478 g_9e9478_shared_h
#define g_sceneId g_sceneId_shared_h
#define g_9b9e58 g_9b9e58_shared_h
#define g_9bda58 g_9bda58_shared_h
#define g_9bdaa0 g_9bdaa0_shared_h
#define g_9bdad8 g_9bdad8_shared_h
#define g_gameMode g_gameMode_shared_h
#define pad_getScene06RequestStub pad_getScene06RequestStub_shared_h
#define pad_getCoinEventStub pad_getCoinEventStub_shared_h
#define snd_playSe13eFullVolume snd_playSe13eFullVolume_shared_h
#define result_commitRecordStub result_commitRecordStub_shared_h
#define hud_drawEntryPrompts hud_drawEntryPrompts_shared_h
#define hud_updateCredits hud_updateCredits_shared_h
#define scene_requestId06 scene_requestId06_shared_h
#define scene_NameEntryStepSides scene_NameEntryStepSides_shared_h
#include "symbols.h"
#include "port.h"
#undef g_9e9478
#undef g_sceneId
#undef g_9b9e58
#undef g_9bda58
#undef g_9bdaa0
#undef g_9bdad8
#undef g_gameMode
#undef pad_getScene06RequestStub
#undef pad_getCoinEventStub
#undef snd_playSe13eFullVolume
#undef result_commitRecordStub
#undef hud_drawEntryPrompts
#undef hud_updateCredits
#undef scene_requestId06
#undef scene_NameEntryStepSides

typedef struct {
    unsigned char b00;
    unsigned char b01;
    unsigned char b02;
    unsigned char b03;
    unsigned char b04;
    unsigned char b05;
    unsigned char b06;
    unsigned char b07;
    unsigned char b08;
    unsigned char b09;
    unsigned char b0a;
    unsigned char b0b;
    unsigned char b0c;
    unsigned char b0d;
    unsigned char b0e;
    unsigned char b0f;
    unsigned char b10;
} Set174750;
typedef struct {
    short x;
    short y;
    unsigned short h04;
    unsigned char b06;
    unsigned char b07;
} Slot174750;
typedef struct {
    unsigned char b00;
    unsigned char b01;
    unsigned char b02;
    unsigned char b03;
    unsigned char b04;
    unsigned char b05;
    unsigned char b06;
    unsigned char b07;
    unsigned char b08;
    unsigned short wA;
    unsigned short wC;
    unsigned char bE;
    unsigned char bF;
    Slot174750 q[4];
} Cre174750;
extern Cre174750 g_9b9e10;
extern Set174750 g_9b9e40;
extern int g_9e9478;
extern unsigned short g_sceneId;
extern unsigned char g_9b9e58;
extern unsigned char g_9bda58[];
extern unsigned char g_9bdaa0;
extern unsigned char g_9bdac8;
extern unsigned char g_9bdad0;
extern unsigned char g_9bdad8;
extern unsigned char g_gameMode;
int pad_getScene06RequestStub(void);
unsigned char pad_getCoinEventStub(void);
void snd_playSe13eFullVolume(void);
void result_commitRecordStub(int);
void FUN_00174750(void);
void hud_drawEntryPrompts(Set174750 *, Cre174750 *);
void hud_updateCredits(Set174750 *, Cre174750 *);
void scene_requestId06(void);
void scene_NameEntryStepSides(void);
void FUN_0019f6f0(Set174750 *);
void FUN_0019f700(Cre174750 *);

/* FUN_00174750 0x174750, 1264 bytes */
/* desc: Coin and credit handling outside the attract/menu modes: coin events (sound, which sides changed credits), the
 * continue/credit bookkeeping, pending record commits, then name entry or the entry prompts and the credit display. */
void FUN_00174750(void)
{
    Set174750 set;
    Cre174750 cr;
    unsigned char i;
    unsigned char n;
    int k = 0;

    /* set and cr are never written: FUN_0019f6f0/FUN_0019f700 are empty arcade I/O stubs, so the original copies stack leftovers
       into g_9b9e40/g_9b9e10. The PS2's bytes, read back from g_9b9e10 in both PCSX2 snapshots (main menu, Practice; identical):
       config/port_uninit.tsv */
    PORT_UNINIT_MEM({ unsigned char *u = (unsigned char *)&set, *v = (unsigned char *)&cr; int j;
                      for (j = 0; j < (int)sizeof(set); j++) u[j] = 0; for (j = 0; j < (int)sizeof(cr); j++) v[j] = 0;
                      u[0] = 0x08; u[1] = 0x57; u[2] = 0x40; u[16] = 0xD0; v[16] = 0x04; v[17] = 0x57; v[18] = 0x40; v[32] = 1; })
    if (((((((g_gameMode != 1) && (g_gameMode != 3)) && (g_gameMode != 5)) && (g_gameMode != 8)) &&
          (g_gameMode != 7)) &&
         (g_gameMode != 10)) &&
        (!g_9e9478)) {
        if (g_gameMode == 6) {
            k = 1;
        }
        if (!k) {
            FUN_0019f6f0(&set);
            FUN_0019f700(&cr);
            g_9bdad0 = 0;
            g_9b9e58 = pad_getCoinEventStub();
            if (g_9b9e58 == 1) {
                snd_playSe13eFullVolume();
            } else if (g_9b9e58 == 2) {
                snd_playSe13eFullVolume();
            }
            if ((g_9b9e58 == 1) || (g_9b9e58 == 2)) {
                if (set.b01 == 0) {
                    g_9bdad0 |= 3;
                } else {
                    for (i = 0; i < g_9bdaa0; i++) {
                        if (cr.q[i].h04 != g_9b9e10.q[i].h04) {
                            g_9bdad0 |= 1 << i;
                        }
                    }
                }
            }
            if ((g_9bdad8 & 3) && g_9bdad0) {
                if ((g_sceneId & 0xFF00) != 0x300) {
                    g_9bdac8 = g_9bdad0;
                } else {
                    g_9bdac8 = 0;
                }
            }
            g_9b9e40 = set;
            g_9b9e10 = cr;
        }
        if (pad_getScene06RequestStub() == 0) {
            n = 0;
            for (i = 0; i < g_9bdaa0; i++) {
                if (g_9bda58[i] & 3) {
                    n++;
                }
            }
            for (i = 0; i < g_9bdaa0; i++) {
                if (g_9bda58[i] & 4) {
                    result_commitRecordStub(3);
                    g_9bda58[i] &= ~4;
                }
                if (g_9bda58[i] & 8) {
                    result_commitRecordStub(4);
                    g_9bda58[i] &= ~8;
                }
            }
            if (n) {
                scene_NameEntryStepSides();
            } else if (!k) {
                hud_drawEntryPrompts(&set, &cr);
            }
            hud_updateCredits(&set, &cr);
        } else {
            scene_requestId06();
        }
    }
}
