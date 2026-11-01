/* NON-MATCHING best attempt: best 99.0%: unit of 9 funcs; all match 100% except func_00161AB0 tail (lui %hi order of g_9bdb20/g_9bdb22/g_9b4510 loads differs); tried += orders and explicit temps */
#include "symbols.h"

typedef struct {
    short x, y;
    char pad4[10];
    short x2, y2;
    short a, b;
} Pos161;

/* FUN_00161a40 0x161A40, 768 bytes */
void FUN_00161a40(short *p)
{
    int s = p[0];
    if (s != 0) {
        if (((short)s) % 2) {
            *(int *)(p + 4) = p[1];
            *(int *)(p + 6) = p[2];
        } else {
            *(int *)(p + 4) = 0;
            *(int *)(p + 6) = 0;
        }
        p[0] = p[0] - 1;
    } else {
        *(int *)(p + 4) = 0;
        *(int *)(p + 6) = 0;
    }
}

void func_00161AB0(void)
{
    if (g_9b4510 != 0 || g_9b4508 != 0) {
        unsigned i;
        short ox, dy, dx, oy;
        for (i = 0; i < g_9b6dc0; i++) {
            Pos161 *e = (Pos161 *)g_9b6bc0[i];
            e->x += g_9b4510;
            e->y += g_9b4508;
            e->a += g_9b4510;
            e->b += g_9b4508;
            e->x2 = e->x;
            e->y2 = e->y;
        }
        g_9bdb22.v += g_9b4508;
        g_9bdb20 += g_9b4510;
    }
}

void func_00161BB0(void)
{
    if (g_9b4510 != 0 || g_9b4508 != 0) {
        unsigned i;
        for (i = 0; i < g_9b6dc0; i++) {
            char *c = (char *)g_9b6bc0[i];
            Pos161 *e = (Pos161 *)c;
            if ((*(int *)(c + 0xdc) & 0x300) == 0 && (*(unsigned char *)(c + 0x438) & 0x80) == 0) {
                e->x += g_9b4510;
                e->y += g_9b4508;
                e->a += g_9b4510;
                e->b += g_9b4508;
                e->x2 = e->x;
                e->y2 = e->y;
            }
        }
    }
    g_9b4510 = 0;
    g_9b4508 = 0;
}

int func_00161CA0(void) { return 0; }
int func_00161CB0(void) { return 0; }
int func_00161CC0(void) { return 2; }
int func_00161CD0(void) { return 4; }
int func_00161CE0(void) { return 0; }

int func_00161CF0(int a, float *p, int k)
{
    unsigned char c = k;
    switch (c) {
    case 1:
        p[0] = 1.0f;
        p[2] = 0;
        p[4] = 0;
        break;
    case 2:
        p[1] = 1.0f;
        p[3] = 0;
        p[5] = 0;
        break;
    }
    return 0;
}
