#include "symbols.h"

extern int FUN_001654d0(void *);

/* FUN_001651b0 0x1651B0, 800 bytes */
int FUN_001651b0(Actor *p, int m)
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
    if ((m & 0x200) && (p->flags494 & 0x20000) && (p->flags490 & 2) && !(p->i49c & 0x80000)) {
        return 0x200;
    }
    if ((m & 0x80) && (p->flags494 & 0x4000)) {
        return 0x80;
    }
    if ((m & 0x100) && (p->flags494 & 0x2000)) {
        return 0x100;
    }
    if ((m & 0x40) && (FUN_001654d0(((char *)p)) & 2)) {
        return 0x40;
    }
    if ((m & 0x20) && (FUN_001654d0(((char *)p)) & 1)) {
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
