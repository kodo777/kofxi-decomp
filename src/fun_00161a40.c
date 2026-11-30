#include "symbols.h"
#include "camera.h"

typedef struct {
    short x, y;
    char pad4[10];
    short x2, y2;
    short a, b;
} Pos161;

/* actor_stepShake 0x161A40, 768 bytes */
/* desc: Steps the shake counter, applying the shake offsets on odd counts and zero otherwise. */
void actor_stepShake(short *p)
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

/* desc: adds the pending x/y shift to every listed object and to the camera scroll */
void obj_applyWorldShiftWithCam(void)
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
        *(short *)&g_cam.scrollX += g_9b4510;
        *(short *)&g_cam.scrollY += g_9b4508;
    }
}

/* desc: adds the pending x/y shift to listed objects not flagged out, then zeroes the shift */
void obj_applyWorldShiftAndClear(void)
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

/* desc: entry 0 of size table g_361dd0, apparently paired with loader table g_361de0; returns 0 */
int fx_paramSizeType0(void) { return 0; }
/* desc: entry 1 of table g_361dd0; returns 0 */
int fx_paramSizeType1(void) { return 0; }
/* desc: entry 2 of table g_361dd0; returns 2, the bytes its loader reads */
int fx_paramSizeType2(void) { return 2; }
/* desc: entry 3 of table g_361dd0; returns 4, the bytes its loader reads */
int fx_paramSizeType3(void) { return 4; }
/* desc: entry 0 of loader table g_361de0; does nothing and returns 0 */
int fx_paramLoadNone(void) { return 0; }

/* desc: loader table entry 1: sets one channel to 1.0 with zero velocity and acceleration */
int fx_paramLoadUnit(int a, float *p, int k)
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
