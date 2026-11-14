#include "symbols.h"

extern int FUN_001654d0(void *);

/* FUN_001651b0 0x1651B0, 800 bytes */
int FUN_001651b0(char *p, int m)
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
    if ((m & 0x400) && (*(int *)(p + 0x494) & 0x20000) && (*(int *)(p + 0x490) & 2)) {
        return 0x400;
    }
    if ((m & 0x200) && (*(int *)(p + 0x494) & 0x20000) && (*(int *)(p + 0x490) & 2) && !(*(int *)(p + 0x49c) & 0x80000)) {
        return 0x200;
    }
    if ((m & 0x80) && (*(int *)(p + 0x494) & 0x4000)) {
        return 0x80;
    }
    if ((m & 0x100) && (*(int *)(p + 0x494) & 0x2000)) {
        return 0x100;
    }
    if ((m & 0x40) && (FUN_001654d0(p) & 2)) {
        return 0x40;
    }
    if ((m & 0x20) && (FUN_001654d0(p) & 1)) {
        return 0x20;
    }
    if (m & 0x10) {
        v = *(int *)(p + 0x494);
        if ((v & 0x80000) && (v & 0x20000) && (*(int *)(p + 0x490) & 2)) {
            return 0x10;
        }
    }
    if (m & 8) {
        v = *(int *)(p + 0x494);
        if (!(v & 0x8000000) && (v & 0x400)) {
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
