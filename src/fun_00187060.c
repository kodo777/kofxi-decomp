#include "symbols.h"
extern void FUN_00187e30(int a);

extern void actor_refillPracticeHealth(int a);
extern void actor_applyHealthDelta(int a);
extern void actor_recoverReserveHealth(int a);
extern void actor_regenRecoverableHealth(int a);
extern void actor_applyRecoverableHealthDelta(int a);
extern void actor_applyGaugeS0cDelta(int a);
extern void actor_regenGaugeS0c(int a);
extern void actor_applyGaugeS0eDelta(int a);
extern void actor_regenGaugeS0e(int a);
extern void actor_updateGaugesStub(int a);

/* actor_updateGauges 0x187060, 128 bytes */
/* desc: Runs the actor's per-frame health and gauge update steps in sequence. */
void actor_updateGauges(int a)
{
    actor_refillPracticeHealth(a);
    actor_applyHealthDelta(a);
    actor_recoverReserveHealth(a);
    actor_regenRecoverableHealth(a);
    actor_applyRecoverableHealthDelta(a);
    actor_applyGaugeS0cDelta(a);
    actor_regenGaugeS0c(a);
    actor_applyGaugeS0eDelta(a);
    actor_regenGaugeS0e(a);
    actor_updateGaugesStub(a);
    FUN_00187e30(a);
}
