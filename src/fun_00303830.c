#include "symbols.h"
extern void gfx_drawPrimTileGrid(char *a);
extern void gfx_drawWorldPolygon(float *a, int b, int c);

extern int fptodp(float f);
extern void gfx_setDarkenLevelStub(int a);
extern void gfx_setDrawFlagsStub(int a);
extern void gfx_bindTextureStub(int a);
extern void gfx_setTextureNumStub(int a);
extern void gfx_drawWorldVerts(char *a, int b, int c, int d);

/* gfx_drawPrimQueue 0x303830, 512 bytes */
/* desc: Walks the primitive draw queue and draws each entry according to its type. */
void gfx_drawPrimQueue(void)
{
    int i;
    if (g_9bd9c8 & 2) {
        gfx_setDarkenLevelStub(fptodp(*(float *)&g_9bd9c0));
        gfx_beginDarkenStub();
    }
    for (i = 0; i < (unsigned short)g_1d11530; i++) {
        char *p = *(char **)&g_1d11540[i];
        if (p != 0) {
            switch (*(unsigned char *)(p + 0x8b)) {
            case 0:
                if (*(int *)(p + 0x78) == 0) {
                    gfx_setDrawFlagsStub(0);
                } else {
                    gfx_setDrawFlagsStub(0x2000);
                }
                gfx_bindTextureStub(*(int *)(p + 4));
                gfx_setTextureNumStub(*(short *)(p + 0x80));
                gfx_drawWorldVerts(p + 8, 4, *(int *)(p + 0x7c), 0);
                break;
            case 1: {
                float v[16];
                v[0] = *(float *)(p + 8);
                v[1] = *(float *)(p + 0xc);
                v[2] = *(float *)(p + 0x10);
                *(int *)&v[3] = *(int *)(p + 0x1c);
                v[4] = *(float *)(p + 0x24);
                v[5] = *(float *)(p + 0x28);
                v[6] = *(float *)(p + 0x2c);
                *(int *)&v[7] = *(int *)(p + 0x38);
                v[8] = *(float *)(p + 0x40);
                v[9] = *(float *)(p + 0x44);
                v[10] = *(float *)(p + 0x48);
                *(int *)&v[11] = *(int *)(p + 0x54);
                v[12] = *(float *)(p + 0x5c);
                v[13] = *(float *)(p + 0x60);
                v[14] = *(float *)(p + 0x64);
                *(int *)&v[15] = *(int *)(p + 0x70);
                gfx_drawWorldPolygon(v, 4, *(int *)(p + 0x7c));
                break;
            }
            case 2:
                gfx_drawPrimCircle((float *)p);
                break;
            case 3:
                gfx_drawPrimTileGrid(p);
                break;
            }
        }
    }
    if (g_9bd9c8 & 2) {
        gfx_endDarkenStub();
    }
}
