/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_sides g_sides_shared_h
#define side_swapMemberOrder side_swapMemberOrder_shared_h
#define side_rotateMemberOrder side_rotateMemberOrder_shared_h
#define pad_clearSlotFlags pad_clearSlotFlags_shared_h
#include "symbols.h"
#include "camera.h"
#undef g_sides
#undef side_swapMemberOrder
#undef side_rotateMemberOrder
#undef pad_clearSlotFlags

typedef struct {
    char unk0[73];
    char b49;
    char unk74[1];
    char b4b;
    char unk76[13];
    char b59;
    char unk90[1];
    char b5b;
    char unk92[42];
    short s134;
    short s136;
    char unk138[1];
    unsigned char kind;
    char unk140[4];
    unsigned short h90;
    char unk146[6];
} Fdraw1859f0;
typedef struct {
    short a0;
    short a2;
    short a4;
    short a6;
    short a8;
    short a10;
    short a12;
    short a14;
    short a16;
    short a18;
    short a20;
    short a22;
    short a24;
    short a26;
    short a28;
    short a30;
    short a32;
    short a34;
    short a36;
    short a38;
    short a40;
    short a42;
    short a44;
    short k;
    short n;
    short reload;
    short a52[2][3];
    char b40;
    char b41;
    char b42;
    char b43;
    char b44;
    char b45;
    short a70;
    short a72;
} Rpt1859f0;
typedef struct {
    short h00;
    short h02;
    char unk4[68];
    int i48;
    int i4c;
    char unk80[60];
    unsigned char b8c;
    char unk141[15];
    int i9c;
    char unk160[60];
    unsigned int idc;
    int ie0;
    int ie4;
    unsigned short he8;
    unsigned short hea;
    unsigned short hec;
    unsigned short hee;
    unsigned short hf0;
    unsigned short hf2;
    unsigned short hf4;
    unsigned char bf6;
    unsigned char bf7;
    char unk248[264];
    unsigned char *p200;
    char b204;
    char unk517[95];
    unsigned char b264;
    char unk613[3];
    char x616[8];
    int i270;
    char unk628[13];
    unsigned char b281;
    char unk642[10];
    int i28c;
    char unk656[2];
    unsigned short h292;
    short h294;
    char unk662[6];
    char x668[8];
    char unk676[112];
    Fdraw1859f0 draw;
    char unk940[64];
    unsigned char b3ec;
    char unk1005[151];
    char x1156[8];
    int fl[3];
    int fl2[3];
    unsigned char b4a4;
    char unk1189[1];
    Rpt1859f0 g;
    unsigned char b4f0;
    char unk1265[5];
    short h4f6;
    unsigned short h4f8;
    short h4fa;
    short h4fc;
    short h4fe;
    short h500;
    short h502;
    char unk1284[3];
    unsigned char b507;
    char unk1288[4];
    short h50c;
    char unk1294[42];
    unsigned int i538;
    char unk1340[65];
    char b57d;
    char unk1406[100];
    short h5e2;
    char unk1508[13];
    char b5f1;
    char unk1522[6];
    char x1528[8];
} Obj1859f0;
typedef struct {
    char unk0;
    unsigned char b01;
    char unk2[6];
    short h08;
    short h0a;
    short h0c;
    short h0e;
    char b10;
    char unk17[7];
    char b18;
    char b19;
    char unk26[6];
} Member1859f0;
typedef struct {
    char unk0[3];
    unsigned char b03;
    char unk4[1];
    unsigned char b05;
    char unk6[1];
    char b07;
    char unk8[4];
    int i0c;
    unsigned char b10;
    char unk11[7];
    unsigned short h18;
    unsigned short h1a;
    char unk1C[12];
    unsigned char b28[3];
    char b2b;
    char unk2C[2];
    short h2c;
    short h2e[3];
    short h34;
    char unk38[4];
    int i3c;
    char unk40[36];
    Task *t84;
    Task *t88;
    Task *sub[3];
    Task *tasks[3];
    char unk84[200];
    Member1859f0 team[3];
    char unk1AC[148];
    short h1f0;
    char unk242[6];
} Player1859f0;
typedef struct {
    unsigned char id;
    char pad1[3];
    unsigned char st[3];
    char pad7[3];
    unsigned char last[3];
    char pad13[3];
    unsigned char cur[3];
    unsigned char b13;
    short h14;
    unsigned char b16;
    char pad23;
    short h18;
    short h1a;
    unsigned short h1c;
    char buf[2];
} Padw1859f0;
extern Player1859f0 g_sides[4];
Task *side_getOpponentPointTask(unsigned int id);
void FUN_001859f0(Padw1859f0 *w, short r);
unsigned char side_getOpponentIndex(int id);
void side_swapMemberOrder(int id, int a, int b);
void side_rotateMemberOrder(int id);
void pad_clearSlotFlags(unsigned char side, int n);

/* FUN_001859f0 0x1859F0, 1216 bytes */
void FUN_001859f0(Padw1859f0 *w, short r)
{
    short d;
    unsigned char cur;
    unsigned char nxt;
    unsigned char lo;
    unsigned char hi;
    Task *tn1;
    Task *tn2;
    Obj1859f0 *bn;
    Obj1859f0 *qn;
    Task *tc1;
    Task *tc2;
    Obj1859f0 *ac;
    Obj1859f0 *qc;
    Task *ot;
    short *x;
    unsigned short tA[4] = {64, 83, 72, 76};
    int tB[4] = {3, 10, 12, 3};
    int tC[4] = {4, 11, 13, 9};
    Player1859f0 *pa;
    Player1859f0 *pb;

    pa = &g_sides[w->id];
    pb = &g_sides[side_getOpponentIndex(w->id)];
    hi = (r & 240) >> 4;
    lo = (r & 15) + 1;
    cur = g_sides[w->id].b03;
    nxt = g_sides[w->id].b28[lo];
    tc1 = g_sides[w->id].sub[cur];
    ac = tc1->work;
    tc2 = g_sides[w->id].tasks[cur];
    qc = tc2->work;
    tn1 = g_sides[w->id].sub[nxt];
    bn = tn1->work;
    tn2 = g_sides[w->id].tasks[nxt];
    qn = tn2->work;
    ot = side_getOpponentPointTask(qn->idc);
    x = ot->work;
    if (tc1 == 0) {
        return;
    }
    if (tc2 == 0) {
        return;
    }
    if (tn1 == 0) {
        return;
    }
    if (tn2 == 0) {
        return;
    }
    w->last[cur] = tC[hi];
    qc->draw.h90 = qc->draw.h90 | 32;
    qc->draw.b49 = 0;
    qc->draw.b4b = 0;
    qc->draw.b59 = 0;
    qc->draw.b5b = 0;
    w->last[nxt] = tB[hi];
    qn->hf2 = tA[hi];
    qn->draw.h90 = qn->draw.h90 & ~32;
    qn->draw.h90 = qn->draw.h90 & ~0x80;
    qn->draw.b49 = 0;
    qn->draw.b4b = 0;
    qn->draw.b59 = 0;
    qn->draw.b5b = 0;
    w->b13 = qc->b8c;
    pad_clearSlotFlags(w->id, 16);
    switch (hi) {
    case 0:
    case 2:
        w->h14 = pa->h1f0;
        d = 820;
        if (w->b13 & 2) {
            d = -d;
        }
        qn->h00 = w->h14 + d;
        qn->b8c = w->b13;
        break;
    case 1:
        w->h14 = pb->h1f0;
        d = 820;
        if (w->b13 & 2) {
            d = -d;
        }
        qn->h00 = w->h14 + d;
        qn->b8c = w->b13;
        break;
    case 3:
        d = 820;
        qn->b8c = w->b13 & ~2;
        if (qc->h00 < pb->h1f0) {
            w->h14 = g_cam.marginLeft;
            qn->h00 = w->h14 - d;
            qn->b8c |= 2;
        } else {
            w->h14 = g_cam.marginRight;
            qn->h00 = w->h14 + d;
        }
        break;
    default:
        w->h14 = pa->h1f0;
        d = 820;
        if (w->b13 & 2) {
            d = -d;
        }
        qn->h00 = w->h14 + d;
        qn->b8c = w->b13;
        break;
    }
    qn->h02 = 672;
    qn->i48 = 0;
    qn->i4c = 0;
    g_sides[w->id].t84 = tn2;
    g_sides[w->id].b03 = nxt;
    g_sides[w->id].h34 = 600;
    if (hi == 3) {
        side_rotateMemberOrder(w->id);
    } else {
        side_swapMemberOrder(w->id, 0, lo);
    }
}
