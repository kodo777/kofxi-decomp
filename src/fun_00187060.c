#include "symbols.h"
extern void actor_regenSkillGauge(int a);

extern void actor_refillPracticeHealth(int a);
extern void actor_applyHealthDelta(int a);
extern void actor_recoverReserveHealth(int a);
extern void actor_regenRecoverableHealth(int a);
extern void actor_applyRecoverableHealthDelta(int a);
extern void actor_applyStunDamage(int a);
extern void actor_regenStunGauge(int a);
extern void actor_applyGuardGaugeDamage(int a);
extern void actor_regenGuardGauge(int a);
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
    actor_applyStunDamage(a);
    actor_regenStunGauge(a);
    actor_applyGuardGaugeDamage(a);
    actor_regenGuardGauge(a);
    actor_updateGaugesStub(a);
    actor_regenSkillGauge(a);
}
