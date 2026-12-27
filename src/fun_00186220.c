/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_sides g_sides_shared_h
#define side_getMemberTask side_getMemberTask_shared_h
#define actor_runPreUpdate actor_runPreUpdate_shared_h
#define actor_runPartnerChecks actor_runPartnerChecks_shared_h
#include "symbols.h"
#undef g_sides
#undef side_getMemberTask
#undef actor_runPreUpdate
#undef actor_runPartnerChecks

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
} Fdraw186220;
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
} Rpt186220;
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
    Fdraw186220 draw;
    char unk940[64];
    unsigned char b3ec;
    char unk1005[151];
    char x1156[8];
    int fl[3];
    int fl2[3];
    unsigned char b4a4;
    char unk1189[1];
    Rpt186220 g;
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
} Obj186220;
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
} Member186220;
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
    Member186220 team[3];
    char unk1AC[148];
    short h1f0;
    char unk242[6];
} Player186220;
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
} Padw186220;
extern Player186220 g_sides[4];
Task *side_getMemberTask(int player);
void actor_runPreUpdate(Obj186220 *p);
void actor_updateFlagHandlers(Obj186220 *p);
Padw186220 *side_getSlot1ActorById(int id);
short actor_runPartnerChecks(Obj186220 *p);
void actor_startPartnerAnim(Obj186220 *p);
void actor_startPartnerAnim(Obj186220 *p);
void actor_updateFlagHandlers(Obj186220 *p);

/* FUN_00186220 0x186220, 560 bytes */
void FUN_00186220(Task *t)
{
    Padw186220 *pw;
    Obj186220 *a;
    short act;
    unsigned int port;
    Task *tt;
    Task *nt;
    Obj186220 *q;
    unsigned char go = 1;
    Obj186220 *fl;
    a = t->work;
    nt = side_getMemberTask(a->idc);
    q = nt->work;
    pw = side_getSlot1ActorById(q->idc);
    port = (a->idc & 12) >> 2;
    tt = g_sides[port].t84;
    fl = tt->work;
    actor_runPreUpdate(q);
    if (q->hec == 81) {
        q->bf6 = 8;
    } else if (q->hec == 159 || (q->fl2[0] & 0x10000000)) {
        if (fl == q) {
            q->bf6 = 2;
            q->hf0 = 0;
            actor_startPartnerAnim(q);
            q->fl2[0] &= 0xEFFFFFFF;
            pw->b16 &= 252;
            go = 0;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->bf6 = 8;
            go = 0;
        }
    } else if (q->hec == 0) {
        if (fl == q) {
            q->bf6 = 2;
            pw->b16 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->bf6 = 8;
            go = 0;
        }
    } else if (q->hec == 5) {
        if (fl == q) {
            q->bf6 = 2;
            pw->b16 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->bf6 = 8;
            go = 0;
        }
    } else if (q->fl[2] & 1) {
        q->bf6 = 2;
        pw->b16 &= 252;
    } else if (q->fl[2] & 512) {
        q->bf6 = 2;
        pw->b16 &= 252;
    }
    if (go) {
        if ((act = actor_runPartnerChecks(q)) != -1) {
            q->hf0 = act;
            actor_startPartnerAnim(q);
        }
    }
    actor_updateFlagHandlers(q);
    return;
}
