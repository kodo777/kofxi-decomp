/* NON-MATCHING best attempt: best 73.7%: register alloc/load order of prologue differs (target keeps x in t1, loads hi/lo late), 4 bytes larger; tried hoisting loads, short temps, typed arrays, load order */
#include "symbols.h"

typedef struct { short x, y, z; char c6, c7, c8, c9; int w; } RecA;
typedef struct { short x, y, z; char c6, c7, c8, c9; unsigned short w; } RecB;
extern unsigned char g_9bdb94[];
extern unsigned char g_9bdc9d[];
extern unsigned char g_9bda58[];
extern unsigned char g_9bdb64[];

/* FUN_0017cff0 0x17CFF0, 624 bytes */
void FUN_0017cff0(unsigned char id)
{
    int off = id * 0x248;
    unsigned char *p = g_9bdc9d + off;
    unsigned short wb = *(unsigned short *)(g_9bdb64 + off);
    int wa = *(int *)(g_9bdb94 + off);
    short x = p[0];
    short y = p[0x20];
    short z = p[0x40];
    unsigned char hi = g_9bb828[id];
    unsigned char lo = g_9bb820[id];
    int j;
    RecA *a;
    RecB *b;
    if (g_9bda58[id] & 1) {
        if (g_gameMode == 4)
            a = (RecA *)g_92edf0;
        else if (g_gameMode == 2)
            a = (RecA *)g_92ed50;
        else
            a = (RecA *)g_92ee90;
        for (j = 9; j >= 0; j--) {
            if (j < 9 && j >= 0) {
                a[j + 1].x = a[j].x;
                a[j + 1].y = a[j].y;
                a[j + 1].z = a[j].z;
                a[j + 1].c6 = a[j].c6;
                a[j + 1].c7 = a[j].c7;
                a[j + 1].c8 = a[j].c8;
                a[j + 1].c9 = 0;
                a[j + 1].w = a[j].w;
            }
            if (j == hi)
                break;
        }
        a[hi].x = x;
        a[hi].y = y;
        a[hi].z = z;
        a[hi].c6 = 32;
        a[hi].c7 = 32;
        a[hi].c8 = 32;
        a[hi].c9 = 32;
        a[hi].w = wa;
    }
    if (g_9bda58[id] & 2) {
        if (g_gameMode == 6)
            b = (RecB *)g_92ec50;
        else
            b = (RecB *)g_92ecd0;
        for (j = 9; j >= 0; j--) {
            if (j < 9 && j >= 0) {
                b[j + 1].x = b[j].x;
                b[j + 1].y = b[j].y;
                b[j + 1].z = b[j].z;
                b[j + 1].c6 = b[j].c6;
                b[j + 1].c7 = b[j].c7;
                b[j + 1].c8 = b[j].c8;
                b[j + 1].c9 = 0;
                b[j + 1].w = b[j].w;
            }
            if (j == lo)
                break;
        }
        b[lo].x = x;
        b[lo].y = y;
        b[lo].z = z;
        b[lo].c6 = 32;
        b[lo].c7 = 32;
        b[lo].c8 = 32;
        b[lo].c9 = 0;
        b[lo].w = wb;
    }
}
