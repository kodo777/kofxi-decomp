#include "symbols.h"

extern int actor_getChildContactFlags(void *);

/* actor_getSlotCancelCondition 0x1651B0, 800 bytes */
/* desc: Variant of the cancel-condition test used when re-checking a stored command slot; returns the first satisfied bit of the
 * mask, or 0. */
int actor_getSlotCancelCondition(Actor *p, int m)
{
    int v;
    if (m & 0x8000) {
        return 0x8000;
    }
    if ((m & 0x4000) && (p->flags490 & 2)) {
        return 0x4000;
    }
    if (m & 0x2000) {
        v = p->flags494;
        if ((v & 0x80000) && (v & 0x20000) && (p->flags490 & 2)) {
            return 0x2000;
        }
    }
    if (m & 0x1000) {
        v = p->flags494;
        if (!(v & 0x80000) && (v & 0x20000) && (p->flags490 & 2)) {
            return 0x1000;
        }
    }
    if (m & 0x800) {
        v = p->flags494;
        if (!(v & 0x80000) && (v & 0x800) && (p->flags490 & 2)) {
            return 0x800;
        }
    }
    if ((m & 0x400) && (p->flags494 & 0x20000) && (p->flags490 & 2)) {
        return 0x400;
    }
    if ((m & 0x200) && (p->flags494 & 0x20000) && (p->flags490 & 2) && !(p->restrictFlags & 0x80000)) {
        return 0x200;
    }
    if ((m & 0x80) && (p->flags494 & 0x4000)) {
        return 0x80;
    }
    if ((m & 0x100) && (p->flags494 & 0x2000)) {
        return 0x100;
    }
    if ((m & 0x40) && (actor_getChildContactFlags(((char *)p)) & 2)) {
        return 0x40;
    }
    if ((m & 0x20) && (actor_getChildContactFlags(((char *)p)) & 1)) {
        return 0x20;
    }
    if (m & 0x10) {
        v = p->flags494;
        if ((v & 0x80000) && (v & 0x20000) && (p->flags490 & 2)) {
            return 0x10;
        }
    }
    if (m & 8) {
        v = p->flags494;
        if (!(v & 0x8000000) && (v & 0x400)) {
            return 8;
        }
    }
    if ((m & 4) && (p->flags494 & 0x8000)) {
        return 4;
    }
    if ((m & 2) && (p->flags498 & 0x40000000)) {
        return 2;
    }
    return 0;
}
