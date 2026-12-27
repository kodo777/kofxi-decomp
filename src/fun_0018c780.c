/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define mem_setBytes mem_setBytes_shared_h
#define actor_getDamageLevel actor_getDamageLevel_shared_h
#define FUN_00190dd0 FUN_00190dd0_shared_h
#define side_addI44 side_addI44_shared_h
#define actor_calcAttackDamage actor_calcAttackDamage_shared_h
#define FUN_0018c600 FUN_0018c600_shared_h
#define actor_calcAttackParam9Loss actor_calcAttackParam9Loss_shared_h
#define side_getMemberActor side_getMemberActor_shared_h
#include "symbols.h"
#undef mem_setBytes
#undef actor_getDamageLevel
#undef FUN_00190dd0
#undef side_addI44
#undef actor_calcAttackDamage
#undef FUN_0018c600
#undef actor_calcAttackParam9Loss
#undef side_getMemberActor

typedef struct {
    short h00;
    short h4a8;
    char unk4[18];
    short h4bc;
    char unk24[6];
    short h4c4;
    char unk32[20];
    short gauge[2][3];
    char unk64[6];
    short h4ec;
    short h4ee;
} Hits18c780;
typedef struct Ftr18c780 {
    short x;
    short y;
    char unk4[24];
    int i1c;
    char unk32[108];
    unsigned char b8c;
    char unk141[79];
    unsigned int idc;
    char unk224[10];
    unsigned short hea;
    char unk236[6];
    short hf2;
    char unk244[4];
    unsigned int if8;
    char unk252[395];
    unsigned char b287;
    char unk648[231];
    unsigned char b36f;
    char unk880[284];
    int fl[6];
    char unk1188[2];
    Hits18c780 h;
    unsigned char b4f0;
    char unk1265[27];
    short h50c;
    char unk1294[10];
    struct Ftr18c780 *p518;
} Ftr18c780;
int actor_getDamageSourceId(Ftr18c780 *p);
short actor_getAttackParam(unsigned short chr, unsigned short r, int n);
void mem_setBytes(void *p, int c, int n);
int actor_getDamageLevel(int dmg);
short FUN_00190dd0(unsigned int id, unsigned int n);
void side_addI44(unsigned int port, unsigned int n);
void side_pushDamageRecord(int port, void *hit);
void training_guarded(int side);

/* callers pass a ninth argument on the stack (an output record) that the definitions do not read */
short actor_calcAttackDamage(unsigned int, unsigned short, unsigned int, unsigned int, unsigned short, unsigned int, unsigned short, int, void *);
short FUN_0018c600(unsigned int, unsigned short, unsigned int, unsigned int, unsigned short, unsigned int, unsigned short, int, void *);
short actor_calcAttackParam9Loss(unsigned int, unsigned short, unsigned int, unsigned int, unsigned short, unsigned int, unsigned short, int, void *);
struct Ftr18c780 *side_getMemberActor(unsigned int);

/* FUN_0018c780 0x18C780, 1184 bytes */
void FUN_0018c780(Ftr18c780 *p, unsigned char kind)
{
    Ftr18c780 *att;
    Ftr18c780 *q;
    short dmg;
    short stun;
    short guard;
    int l32;
    short s30;
    int r;
    int l24;
    int l16;
    struct {
        char unk0[8];
        char b08;
        char unk9;
        short h0a;
        short h0c;
    } hit;

    dmg = 0;
    stun = 0;
    guard = 0;
    l32 = 0;
    s30 = 0;
    r = 0;
    mem_setBytes(&hit, 0, 14);
    att = p->p518;
    q = side_getMemberActor(att->idc);
    r = p->b36f;
    if (att) {
        switch (kind) {
        case 0:
            q->h.gauge[0][1] += actor_getAttackParam(att->hea, r, 11);
            p->h.gauge[0][1] += actor_getAttackParam(att->hea, r, 13) + 1;
            if (att->fl[2] & 0x400000) {
                l24 = 1;
            } else {
                l24 = 0;
            }
            dmg = actor_calcAttackDamage(actor_getDamageSourceId(p), p->hea, p->if8, actor_getDamageSourceId(att), att->hea, q->if8, p->b36f,
                                l24, &hit);
            stun = FUN_0018c600(actor_getDamageSourceId(p), p->hea, p->if8, actor_getDamageSourceId(att), att->hea, q->if8, p->b36f,
                                 l24, &hit);
            l32 = actor_getAttackParam(att->hea, r, 15) * 100;
            l16 = actor_getDamageLevel(dmg);
            p->h.h4ec = p->h.h4ec - FUN_00190dd0(att->idc, l16);
            p->h.h4ee = maxS16(p->h.h4ee, l16);
            break;
        case 1:
            s30 = actor_getAttackParam(att->hea, r, 11);
            if (s30) {
                s30 /= 4;
                if (s30) {
                    q->h.gauge[0][1] += s30;
                } else {
                    q->h.gauge[0][1]++;
                }
            }
            p->h.gauge[0][1]++;
            l24 = 2;
            dmg = actor_calcAttackDamage(actor_getDamageSourceId(p), p->hea, p->if8, actor_getDamageSourceId(att), att->hea, q->if8, p->b36f,
                                l24, &hit);
            guard = actor_calcAttackParam9Loss(actor_getDamageSourceId(p), p->hea, p->if8, actor_getDamageSourceId(att), att->hea, q->if8, p->b36f,
                                  l24, &hit);
            break;
        case 2:
            s30 = actor_getAttackParam(att->hea, r, 11);
            if (s30) {
                s30 /= 4;
                if (s30) {
                    q->h.gauge[0][1] += s30;
                } else {
                    q->h.gauge[0][1]++;
                }
            }
            p->h.gauge[0][1]++;
            l24 = 3;
            dmg = actor_calcAttackDamage(actor_getDamageSourceId(p), p->hea, p->if8, actor_getDamageSourceId(att), att->hea, q->if8, p->b36f,
                                l24, &hit);
            guard = 0;
            break;
        }
        if (att->idc & 0x100000) {
            stun = 0;
            guard = 0;
            l32 = 0;
        }
        if (att->if8 & 0x800008) {
            stun = 0;
        }
        p->h.h4a8 += dmg;
        p->h.h4bc += stun;
        p->h.h4c4 += guard;
        side_addI44((att->idc & 12) >> 2, l32);
        hit.h0a = -stun;
        hit.h0c = -guard;
        hit.b08 = l24;
        side_pushDamageRecord((att->idc & 12) >> 2, &hit);
    }
}
