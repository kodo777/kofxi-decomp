/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_getAnimAttrType actor_getAnimAttrType_shared_h
#include "symbols.h"
#undef actor_getAnimAttrType

typedef struct {
    short a;
    short b;
    short c;
} Intry147c80;
typedef struct {
    int i00;
    int i04;
    unsigned short *i08;
    unsigned short *i0c;
    unsigned short h10[2];
    unsigned short h14;
    unsigned short h16[4];
    char pad30[2];
    int i20;
    short h24[13];
    unsigned short h3e;
    short h40;
    short h42;
    short h44;
    short h46;
    unsigned char b48;
    unsigned short h4a;
    Intry147c80 t[8];
    unsigned short h7c;
    int i80[2];
    unsigned short *i88[2];
} Inputs147c80;
typedef struct {
    int i00;
    int i04;
    unsigned int i08;
    char unk12[7];
    unsigned char b13;
    char unk20[5];
    unsigned char b19;
    char unk26[2];
} Motst147c80;
typedef struct {
    short x;
    short y;
    float z;
    unsigned char b08;
    char unk9[15];
    int vx;
    int vy;
    int i20;
    int i24;
    char unk40[8];
    unsigned char b30;
    unsigned char b31;
    char unk50[10];
    short h3c;
    short h3e;
    char unk64[8];
    int i48;
    int i4c;
    char unk80[20];
    unsigned char b64;
    unsigned char b65;
    int i68;
    int i6c;
    unsigned char b70;
    int i74;
    float ang;
    float turn;
    float turn2;
    short h84;
    short h86;
    short tx;
    short ty;
    unsigned char b8c;
    char unk141[3];
    float scale;
    float scale2;
    char unk152[68];
    unsigned int idc;
    char unk224[10];
    unsigned short hea;
    unsigned short hec;
    char unk238[2];
    unsigned short hf0;
    unsigned short hf2;
    char unk244[3];
    unsigned char bf7;
    char unk248[368];
    Motst147c80 mot;
    char unk644[204];
    short h350;
    short h352;
    char unk852[3];
    unsigned char b357;
    unsigned char b358;
    char unk857[70];
    unsigned char b39f;
    char unk928[4];
    unsigned short h3a4;
    char unk934[66];
    unsigned char b3e8;
    unsigned char b3e9;
    char unk1002[2];
    unsigned char b3ec;
    Inputs147c80 in;
    char unk1152[2];
    unsigned short h482;
    unsigned short h484;
    unsigned short h486;
    unsigned short h488;
    char unk1162[2];
    unsigned int fl[3];
    unsigned int fl2[3];
    char unk1188[4];
    short h4a8;
    char unk1194[6];
    short h4b0;
    char unk1202[10];
    short h4bc;
    char unk1214[6];
    short h4c4;
    char unk1222[20];
    short h4da[2];
    char unk1246[2];
    short h4e0[5];
    unsigned char b4ea;
    char unk1259[245];
    unsigned short h5e0;
    char unk1506[2];
    unsigned char b5e4;
    char unk1509[11];
    unsigned char b5f0;
    unsigned char b5f1;
    char unk1522[2];
    int i5f4;
    char x1528[4];
} Ftr147c80;
typedef struct Task147c80 {
    char unk0[16];
    Ftr147c80 *i10;
    char unk20[12];
    short h20;
} Task147c80;
Ftr147c80 *actor_getOwnerActor(Ftr147c80 *o);
unsigned char actor_getAnimAttrType(int id, short b, unsigned short c);
int actor_requestScriptJump(Ftr147c80 *o, unsigned short act);

/* FUN_00147c80 0x147C80, 608 bytes */
int FUN_00147c80(unsigned short *p, Ftr147c80 *o, Task147c80 *t)
{
    short unused;
    Ftr147c80 *own;
    unsigned short mask;
    unsigned char k;
    unsigned char hit;
    unsigned char all;
    unsigned short got;
    unsigned short act2;
    unsigned short act1;
    unsigned short act0;

    hit = 0;
    all = 0;
    got = 0;
    act0 = *p++;
    act1 = *p++;
    act2 = *p++;
    mask = *p++;
    own = actor_getOwnerActor(o);
    if (mask == 0 || mask == 1) {
        hit = 1;
    } else {
        if (mask & 1) {
            all = 1;
        }
        if ((mask & 2)) {
            if (!(own->fl[2] & 1)) {
                k = actor_getAnimAttrType((unsigned short)own->hea, own->bf7, own->hec);
                if (k == 0) {
                    got |= 2;
                }
            }
        }
        if ((mask & 4)) {
            if ((own->fl[2] & 1)) {
                got |= 4;
                hit = 1;
            }
        }
        if ((mask & 8)) {
            if (!(own->fl[2] & 1)) {
                k = actor_getAnimAttrType((unsigned short)own->hea, own->bf7, own->hec);
                if (k == 80) {
                    got |= 8;
                }
            }
        }
        if ((mask & 16) && !(own->fl[2] & 1)) {
            k = actor_getAnimAttrType((unsigned short)own->hea, own->bf7, own->hec);
            if (k == 48) {
                got |= 16;
            }
        }
        if ((mask & 32) && !(own->fl[2] & 1)) {
            k = actor_getAnimAttrType((unsigned short)own->hea, own->bf7, own->hec);
            if (k == 64) {
                got |= 32;
            }
        }
        if (all) {
            got |= 1;
            if (got == mask) {
                hit = 1;
            }
        } else if (got & mask) {
            hit = 1;
        }
    }
    if (hit) {
        if (own->fl[1] & 0x2000) {
            actor_requestScriptJump(own, act2);
        } else if (own->fl[0] & 8) {
            actor_requestScriptJump(own, act1);
        } else {
            actor_requestScriptJump(own, act0);
        }
    }
    return 4;
}
