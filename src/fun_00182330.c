#include "symbols.h"

extern volatile int g_363ca0[];
extern void actor_requestSpriteAnim(unsigned short a, int *b);
extern void actor_clearBranchCallbacks(Actor *p);
extern void actor_recordLinkedPair(void *p, unsigned short v);


/* actor_loadBranchEntry 0x182330, 1296 bytes */
/* desc: Reads the next branch script entry, requests its animation and builds the branch callback lists from its flag bits. */
void actor_loadBranchEntry(Actor *p, int arg)
{
    int n3 = 0, n2 = 0;
    int s1;
    int s0;
    int i;
    int *q;
    int j;

    s1 = (unsigned short)(*p->branchScriptPtr++ | (p->branchEntryBits & 0x4000));
    if (!(s1 & 0x8000)) {
        s0 = (unsigned short)*p->branchScriptPtr++;
        p->branchEntryBits = (s0 << 16) | s1;

        if (p->contactResultBits & 0x100) {
            p->flags498 &= ~0x2000;
        } else if (p->koDizzyCrushBits & 0xC0) {
            p->flags498 &= ~0x2000;
        } else if (p->branchEntryBits & 0x2000) {
            p->flags498 |= 0x2000;
        } else {
            p->flags498 &= ~0x2000;
        }

        j = (p->branchEntryBits & 0x30000000) >> 28;
        if (j) {
            switch (j) {
            case 1:
                p->state &= ~0x1C;
                break;
            case 2:
                p->state &= ~0x1C;
                p->state |= 8;
                break;
            }
        }

        p->branchSpriteAnimId = *p->branchScriptPtr++;
        actor_requestSpriteAnim(p->branchSpriteAnimId, (int *)((char *)p + 616));
        actor_clearBranchCallbacks((Actor *)p);

        for (i = 0, q = (int *)g_363ca0; i < 6; i++, q++) {
            if ((s1 >> i) & 1) {
                switch (i) {
                case 0:
                    p->branchCond[n3++] = *q; p->branchCondCount = n3; p->contactResultBits &= ~0x20000;
                    break;
                case 1:
                    p->branchCondAlt[n2++] = *q; p->branchCondAltCount = n2; p->contactResultBits |= 0x20000;
                case 2:
                    p->branchCond[n3++] = *q; p->branchCondCount = n3; p->contactResultBits &= ~0x20000;
                    break;
                case 3:
                    p->branchCondAlt[n2++] = *q; p->branchCondAltCount = n2; p->contactResultBits |= 0x20000;
                case 4:
                    p->branchCond[n3++] = *q; p->branchCondCount = n3; p->contactResultBits &= ~0x20000;
                    break;
                case 5:
                    p->branchCondAlt[n2++] = *q; p->branchCondAltCount = n2; p->contactResultBits |= 0x20000;
                    break;
                }
            }
        }

        for (i = 10; i < 13; i++) {
            if ((s1 >> i) & 1) {
                switch (i - 10) {
                case 0:
                    p->branchCond[n3++] = g_363ca0[i - 4]; p->branchCondCount = n3; p->contactResultBits &= ~0x20000;
                    break;
                case 1:
                    p->branchCond[n3++] = g_363ca0[i - 4]; p->branchCondCount = n3; p->contactResultBits &= ~0x20000;
                    break;
                case 2:
                    p->branchCondAlt[n2++] = g_363ca0[i - 4]; p->branchCondAltCount = n2; p->contactResultBits |= 0x20000;
                    break;
                }
            }
        }

        for (i = 4; i < 12; i++) {
            if ((s0 >> i) & 1) {
                if (i % 2) {
                    p->branchCondAlt[n2++] = g_363ca0[i + 5]; p->branchCondAltCount = n2; p->contactResultBits |= 0x20000;
                } else {
                    p->branchCond[n3++] = g_363ca0[i + 5]; p->branchCondCount = n3; p->contactResultBits &= ~0x20000;
                }
            }
        }

        if (n3 == 0 && n2 == 0) {
            p->branchCond[0] = (int)actor_branchCondNever;
            p->branchCondCount = 1;
        }
        if (p->branchEntryBits & 0xC0) {
            p->branchCondCount = n3;
            if (arg)
                actor_recordLinkedPair(p, (unsigned short)(((unsigned short)((p->branchEntryBits >> 6) << 2)) & 0xC));
        }
        if (p->branchEntryBits & 0x100)
            p->posY = 0x2A0;
        if (p->branchEntryBits & 0x200) {
            if (p->contactActor)
                ((short *)p->contactActor)[1] = 0x2A0;
        }
    } else {
        p->branchEntryBits = (p->branchEntryBits & 0xF0000) | s1;
    }
}
