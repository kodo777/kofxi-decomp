/* NON-MATCHING best attempt: best 99.9%: unchanged (b-15/zext t in v1, target v0). Parked retry 2026-12-15 (explain): with ushort s0 the b chain (lbu b,b-15,zext t) is always created before lbu a, regardless of statement order, kind() helper, decl order, register; target needs the a chain (a-15, andi s0) finished before b-15 in IR. int s0 = (ushort)(a[4]-15): creation follows source order but b-15 still interferes with a-15 (5 words). Load b[4] into kb first (int s0 + opt_dead_assignments off or opt_propagation off): creation lbu b < lbu a < a-15 < b-15 as wanted, but b-15 still interferes with a-15 (andi s0 emitted after b-15), 5 words. t=b[4]; ...; t-=15: 1 word but b-15 sinks into block 2 (layout change). opt_common_subs off worse; comma t=b[4]-(s0=..,15) and inline kindb(b[4],a,&s0) same as int s0. Untried: a shape that emits the andi into s0 before b-15 (e.g. s0 used by a statement between them). */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_testBoxOverlap FUN_00196ae0_shared_h
#define actor_recordHitPoint FUN_00196f10_shared_h
#define actor_loadAttackParam FUN_00197070_shared_h
#include "symbols.h"
#undef actor_testBoxOverlap
#undef actor_recordHitPoint
#undef actor_loadAttackParam

extern char *g_9bd148;
extern int g_9bd170;
extern int g_9bd0f0;
extern short actor_testBoxOverlap(void *a, void *b, int c);
extern void actor_recordBoxContact(void *a, void *b);
extern void actor_recordHitPoint(void *a);
extern void actor_loadAttackParam(void *a);
extern short (*D_366040[])(void *a, void *b);

static inline unsigned short kind(unsigned char *p)
{
    return p[4] - 15;
}

#pragma opt_dead_assignments off
/* actor_resolveBoxPair 0x196410, 624 bytes */
/* desc: Tests two boxes for overlap, runs the clash check when both are kinds 15-27, and records the contact, hit point and attack
 * parameters. */
int actor_resolveBoxPair(unsigned char *a, unsigned char *b)
{
    register unsigned short t;
    unsigned short s0;
    short r;
    unsigned char *s1 = (unsigned char *) g_9bd0c8 + 0x58;
    unsigned char c0, c1;

    if (actor_testBoxOverlap(a, b, *(short *) ((char *) g_9bd0c8 + 0x86)) == -1)
        return -1;
    c0 = a[4];
    c1 = b[4];
    s0 = c0 - 15;
    t = c1 - 15;
    if (s0 < 13 && t < 13) {
        if (D_366040[t](a, b) < 0)
            return -1;
        actor_recordBoxContact(a, b);
        if (g_9bd170 & 0x600c00) {
            if (!(g_9bd0f0 & 0x600c00) && ((unsigned char *) g_9bd0c8)[0x59] < 32) {
                ((unsigned char *) g_9bd0c8)[0x58] = 0;
                ((unsigned char *) g_9bd0c8)[0x59] = 0;
                ((unsigned char *) g_9bd0c8)[0x5b] = 0;
            }
            if (s0 >= 9) {
                unsigned short *p = (unsigned short *) (g_9bd148 + 0x90);
                if (*p & 4)
                    *p = *p | 2;
            }
        } else {
            unsigned short *p = (unsigned short *) (g_9bd148 + 0x90);
            if (*p & 4)
                *p = *p | 2;
        }
        return -1;
    }
    if (g_9bd0f0 & 0x600c00) {
        unsigned short *p;
        actor_recordBoxContact(a, b);
        p = (unsigned short *) (g_9bd148 + 0x90);
        if (*p & 4)
            *p = *p | 2;
        if (g_9bd0f0 & 0x300) {
            actor_recordHitPoint(p);
            actor_loadAttackParam(s1);
        }
        return -1;
    }
    {
        unsigned short *p;
        actor_recordBoxContact(a, b);
        p = (unsigned short *) (g_9bd148 + 0x90);
        if (*p & 4)
            *p = *p | 2;
        if (g_9bd0f0 & 0x300) {
            actor_recordHitPoint(p);
            actor_loadAttackParam(s1);
        }
        return -1;
    }
}
