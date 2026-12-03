#include "symbols.h"

extern void actor_resetSlots3B0(char *p);
extern int actor_initColorEffectState(short *p, int c);
extern void actor_clearBranchState(char *p);
extern void actor_resetFxState(char *p);
extern void actor_resetBranchState(char *p);
extern void com_resetState(char *p);
extern void actor_resetColorEffect(char *p);
extern void actor_resetHitWork(char *p);
extern void actor_clearShake(char *p);

/* actor_initCommonWork 0x189CD0, 240 bytes */
/* desc: Initialises the work area shared by actors, partners and bullets and resets its sub-systems. */
void actor_initCommonWork(int a, short b, char *p)
{
    *(int *)(p + 0xdc) = a;
    *(short *)(p + 0xea) = b;
    *(short *)(p + 0xec) = 0;
    *(unsigned short *)(p + 0xf0) = 0xffff;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    *(unsigned short *)(p + 0xf4) = 0xffff;
    *(unsigned char *)(p + 0xf6) = 0xff;
    *(p + 0xf7) = 0;
    *(short *)(p + 0x5e2) = 0;
    *(int *)(p + 0x48c) = 0;
    *(int *)(p + 0x490) = 0;
    *(int *)(p + 0x494) = 0;
    *(int *)(p + 0x498) = 0;
    *(int *)(p + 0x49c) = 0;
    *(int *)(p + 0x4a0) = 0;
    *(p + 0x4f0) = 0;
    actor_resetSlots3B0(p);
    actor_initColorEffectState((short *)(p + 0x28c), actor_getColorSlotBase(*(int *)(p + 0xdc)));
    actor_initSpriteLayers(p + 0x29c, 3);
    actor_initAnimWork(p + 0x268);
    actor_clearMoveVector(p);
    actor_clearBranchState(p);
    actor_resetFxState(p);
    actor_resetBranchState(p);
    actor_resetFlagHandlers(p);
    com_resetState(p);
    actor_resetColorEffect(p);
    actor_resetHitWork(p);
    actor_clearTimerBlock(p);
    actor_clearShake(p + 0x5f8);
}
