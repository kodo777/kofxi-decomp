/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_sides g_sides_shared_h
#define director_createCtrlTask director_createCtrlTask_shared_h
#include "symbols.h"
#undef g_sides
#undef director_createCtrlTask

typedef struct {
    unsigned char b00;
    unsigned char b01;
    char b02;
    char b03;
    unsigned char b04;
    unsigned char b05;
    unsigned char b06;
    char unk7[9];
    unsigned char b10;
    char unk17[15];
} Member139d50;
typedef struct {
    char unk0[1];
    unsigned char b01;
    unsigned char b02;
    char unk3[2];
    unsigned char b05;
    char unk6[4];
    unsigned char b0a;
    char unkB[29];
    unsigned char b28[3];
    char unk2B[25];
    int i44;
    int i48;
    int i4c;
    unsigned char f50;
    char unk51[251];
    Member139d50 team[3];
    char unk1AC[156];
} Player139d50;
extern Player139d50 g_sides[4];
Task *director_createCtrlTask(int i, int mode, int slot);
int director_isCtrlDone(int i, int slot);
typedef struct {
    unsigned char player;
    char b01;
    char unk2[2];
    short x;
    short y;
    float z;
    char unk12[132];
    short h90;
    char b92;
} Lpanelwork139d50;
typedef struct {
    unsigned char player;
    char state;
    char unk2[2];
    int i04;
    int spr;
} Ofacework139d50;
typedef struct {
    unsigned char player;
    char b01;
    unsigned char b02;
    char b03;
    unsigned char b04;
} Ocursorwork139d50;
void scene_OrderSelectPickedCtrlTask(Task *t);
extern Task *g_415c48[2];
extern Task *g_415c18[2];

/* scene_OrderSelectPickedCtrlTask 0x139D50, 1968 bytes */
/* desc: Per-side order select task that waits for each pick of the side's cursor task and starts the director controls for the
 * picked member. */
void scene_OrderSelectPickedCtrlTask(Task *t)
{
    int j;
    Task *nt;
    Ocursorwork139d50 *cw;
    Lpanelwork139d50 *lr;
    int unused160;
    int unused156;
    Ofacework139d50 *ow;
    char ch = 0;
    unsigned char m;
    int unused144;
    int row;
    int spr;
    int k;
    int name_spr[2][3][3] = {
        {{28, 29, 30}, {22, 23, 24}, {25, 26, 27}}, {{57, 58, 59}, {51, 52, 53}, {54, 55, 56}}
    };
    int face_spr[2][3] = {{13, 15, 18}, {42, 44, 47}};
    int rows[3][3] = {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}};

    ow = t->work;
    switch (ow->state) {
    case 0:
        nt = g_415c48[ow->player];
        lr = nt->work;
        lr->b01 = 16;
        ow->state++;
    case 1:
        nt = g_415c18[ow->player];
        cw = nt->work;
        if (cw->b01 >= 1) {
            ow->i04 = 0;
            m = g_sides[ow->player].b28[0];
            ch = g_sides[ow->player].team[m].b10;
            spr = face_spr[ow->player][g_sides[ow->player].b05 - 1];
            director_createCtrlTask(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[g_sides[ow->player].b05 - 1][k];
                spr = name_spr[ow->player][row][0];
                director_createCtrlTask(spr, 1, 0);
            }
            if (cw->b03) {
                ow->state = 48;
            } else {
                ow->state = 16;
            }
        }
        break;
    case 16:
        nt = g_415c48[ow->player];
        lr = nt->work;
        lr->b01 = 32;
        ow->state++;
    case 17:
        nt = g_415c18[ow->player];
        cw = nt->work;
        if (cw->b01 >= 2) {
            ow->i04 = 0;
            m = g_sides[ow->player].b28[1];
            ch = g_sides[ow->player].team[m].b10;
            spr = face_spr[ow->player][g_sides[ow->player].b05 - 1];
            director_createCtrlTask(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[g_sides[ow->player].b05 - 1][k];
                spr = name_spr[ow->player][row][1];
                director_createCtrlTask(spr, 1, 0);
            }
            if (cw->b03) {
                ow->state = 48;
            } else {
                ow->state = 32;
            }
        }
        break;
    case 32:
        nt = g_415c48[ow->player];
        lr = nt->work;
        lr->b01 = 48;
        ow->state++;
    case 33:
        nt = g_415c18[ow->player];
        cw = nt->work;
        if (cw->b01 >= 3) {
            ow->i04 = 0;
            m = g_sides[ow->player].b28[2];
            ch = g_sides[ow->player].team[m].b10;
            spr = face_spr[ow->player][g_sides[ow->player].b05 - 1];
            director_createCtrlTask(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[g_sides[ow->player].b05 - 1][k];
                spr = name_spr[ow->player][row][2];
                director_createCtrlTask(spr, 1, 0);
            }
            ow->state = 48;
        }
        break;
    case 48:
        nt = g_415c48[ow->player];
        lr = nt->work;
        lr->b01 = 64;
        ow->state++;
    case 49:
        if (director_isCtrlDone(ow->spr, 0)) {
            ow->state++;
        }
        break;
    case 50:
        break;
    case 64:
        spr = face_spr[ow->player][g_sides[ow->player].b05 - 1];
        director_createCtrlTask(spr, 1, 0);
        ow->spr = spr;
        for (j = 0; j < g_sides[ow->player].b05; j++) {
            m = g_sides[ow->player].b28[j];
            ch = g_sides[ow->player].team[m].b10;
            row = rows[g_sides[ow->player].b05 - 1][m];
            spr = name_spr[ow->player][row][j];
            director_createCtrlTask(spr, 1, 0);
        }
        ow->state++;
    case 65:
        if (director_isCtrlDone(ow->spr, 0)) {
            ow->state = 80;
        }
        break;
    case 80:
        break;
    }
}
