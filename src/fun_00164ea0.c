#include "symbols.h"

extern int actor_getChildContactFlags(void *);

/* actor_getCancelCondition 0x164EA0, 784 bytes */
/* desc: Returns the first cancel-condition bit in the mask that the actor currently satisfies (used for the input-time cancel
 * lookup), or 0. */
int actor_getCancelCondition(char *p, int m)
{
    int v;
    if (m & 0x8000) {
        return 0x8000;
    }
    if ((m & 0x4000) && (*(int *)(p + 0x490) & 2)) {
        return 0x4000;
    }
    if (m & 0x2000) {
        v = *(int *)(p + 0x494);
        if ((v & 0x80000) && (v & 0x20000) && (*(int *)(p + 0x490) & 2)) {
            return 0x2000;
        }
    }
    if (m & 0x1000) {
        v = *(int *)(p + 0x494);
        if (!(v & 0x80000) && (v & 0x20000) && (*(int *)(p + 0x490) & 2)) {
            return 0x1000;
        }
    }
    if (m & 0x800) {
        v = *(int *)(p + 0x494);
        if (!(v & 0x80000) && (v & 0x800) && (*(int *)(p + 0x490) & 2)) {
            return 0x800;
        }
    }
    if (m & 0x400) {
        v = *(int *)(p + 0x494);
        if ((v & 0x8000000) && (*(int *)(p + 0x490) & 2) && (v & 0x20000)) {
            return 0x400;
        }
    }
    if (m & 0x200) {
        v = *(int *)(p + 0x494);
        if ((v & 0x20000) && !(*(int *)(p + 0x49c) & 0x80000) && (v & 0x8000000) && (*(int *)(p + 0x490) & 2)) {
            return 0x200;
        }
    }
    if ((m & 0x80) && (*(int *)(p + 0x494) & 0x4000)) {
        return 0x80;
    }
    if ((m & 0x100) && (*(int *)(p + 0x494) & 0x2000)) {
        return 0x100;
    }
    if ((m & 0x40) && (actor_getChildContactFlags(p) & 2)) {
        return 0x40;
    }
    if ((m & 0x20) && (actor_getChildContactFlags(p) & 1)) {
        return 0x20;
    }
    if (m & 0x10) {
        return 0x10;
    }
    if (m & 8) {
        v = *(int *)(p + 0x494);
        if ((v & 0x8000000) && (v & 0x400)) {
            return 8;
        }
    }
    if ((m & 4) && (*(int *)(p + 0x494) & 0x8000)) {
        return 4;
    }
    if ((m & 2) && (*(int *)(p + 0x498) & 0x40000000)) {
        return 2;
    }
    return 0;
}
