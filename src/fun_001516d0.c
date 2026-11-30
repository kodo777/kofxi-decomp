#include "symbols.h"

typedef struct Obj1516 {
    short id;
    unsigned char pad2;
    unsigned char b3;
    float f4;
    float f8;
    char pad[0x98];
    short a4;
    short a6;
} Obj1516;

extern void stage_drawPanelQuad(short *a, void *b, unsigned char c, int d, float f1, float f2);

/* desc: Task created as STAGE PANEL or STAGE COLOR that applies per-stage fixups and draws its panel each frame. */
void stage_PanelTask(void *arg0) {
    Obj1516 *o;
    if (!(g_92f348 & 2)) {
        o = *(Obj1516 **)((char *)arg0 + 0x10);
        if (g_stageId == 7) {
            if (o->id == 0x35) {
                o->a4 = 0x41;
                o->a6 = 0x1B1;
            }
            if (o->id == 0x41 && o->a4 == 0x600) o->a4 = 0x5FF;
            if (o->id == 0x42 && o->a4 == 0x400) o->a4 = 0x3FF;
        } else if (g_stageId == 8) {
            if (o->id == 3 && o->a4 == 0x400) o->a4 = 0x3FF;
            if (o->id == 4 && o->a4 == 0x400) o->a4 = 0x3FF;
            if (o->id == 6 && o->a4 == 0x400) o->a4 = 0x3FF;
        }
        stage_drawPanelQuad(&o->a4, (char *)o + 0xC, o->b3, 0, o->f4, o->f8);
    }
}
