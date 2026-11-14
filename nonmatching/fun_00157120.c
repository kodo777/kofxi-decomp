/* NON-MATCHING best attempt: best 95.9%: switch(13 cases, jump table 0x3dd250-0x3dd290 owned via rodata range) matches except prologue scheduling: target interleaves s2=obj->c5dc->b->e chain via a1/a0 with lw s2 in beqz delay slot and s5=flags&0x80 after (ours hoists s5 into slot / uses v0 temps); jump table label name differs (@82 vs jtbl); g_sides stride 0x249 field written as (char*)&g_sides[0].b28 + a0*0x249 gives extra sll. Tried volatile macros (worse), typed structs (better), s5 placement */
#include "symbols.h"
#include "camera.h"

typedef struct PEnt {
    char p0[0xdc];
    unsigned int f_dc;
    char p1[0xec - 0xe0];
    unsigned short h_ec;
    char p2[0x270 - 0xee];
    unsigned int f_270;
    char p3[0x281 - 0x274];
    unsigned char b_281;
    char p4[0x494 - 0x282];
    unsigned int f_494;
    unsigned int f_498;
    char p5[0x4f0 - 0x49c];
    unsigned char b_4f0;
} PEnt;

typedef struct PObj {
    short x, y;
    char p0[0x266 - 4];
    unsigned short cnt;
    char w268[0x270 - 0x268];
    unsigned int f_270;
    char p3[0x518 - 0x274];
    PEnt *tgt;
    char p4[0x5dc - 0x51c];
    struct PA {
        char p[0x1c];
        struct PB {
            char p[0x10];
            PEnt *e;
        } *b;
    } *c5dc;
    char p5[0x5ec - 0x5e0];
    short ox, oy;
} PObj;

extern int FUN_001601a0(void *);
extern void FUN_00164740(void *, void *);
extern void FUN_00173260(int, int);
extern int FUN_001732c0(int, int);
extern int FUN_00189e10(int);
extern PEnt *FUN_0018a040(int);
extern short g_9bda60;

/* FUN_00157120 0x157120, 832 bytes */
int FUN_00157120(unsigned char *a, PObj *obj)
{
    unsigned int flags;
    PEnt *s2;
    PEnt *s0;
    int i;
    int s5;
    int r;

    flags = (unsigned short)((unsigned short)(a[1] << 8) | a[0]);
    s5 = flags & 0x80;
    s2 = obj->c5dc->b->e;
    if (flags & 0x1000) {
        r = FUN_00189e10((s2->f_dc & 0xc) >> 2);
        FUN_001732c0(r & 0xff, 6);
    }
    for (i = 0; i < 16; i++) {
        if (!(flags & (1 << i)))
            continue;
        switch (i) {
        case 0:
            if (FUN_001601a0(obj->w268))
                return 3;
            break;
        case 1:
            if (FUN_001601a0(obj->w268)) {
                g_sideWork[(s2->f_dc & 0xc) >> 2].i04 = 0;
                return 3;
            }
            break;
        case 2:
            if (s2->f_270 & 0x10)
                return 3;
            break;
        case 3:
            if (obj->f_270 & 0x10)
                break;
            if (s2->f_270 & 0x20)
                return 3;
            break;
        case 4:
            if (s2->f_498 & 0x20)
                return 3;
            break;
        case 5:
            if (FUN_0018a040((s2->f_dc & 0xc) >> 2)->f_494 & 1)
                return 3;
            break;
        case 6:
            if (s2->b_281 & 0x80)
                return 3;
            break;
        case 7:
            if (g_9bda60 == 0)
                return 3;
            if (s2->b_4f0 & 0x80)
                return 3;
            break;
        case 8:
            if (obj->f_270 & 0x49200)
                break;
            obj->cnt--;
            if (obj->cnt > 0)
                break;
            obj->f_270 &= ~0x4000;
            return 3;
        case 9:
            FUN_00164740(obj, s2);
            break;
        case 10:
            s0 = obj->tgt;
            FUN_00164740(obj, s0);
            if (s0->h_ec == 0x57)
                obj->f_270 |= 4;
            else
                obj->f_270 &= ~4;
            if (s0->b_4f0 & 0x80) {
                if (s5)
                    return 3;
            }
            break;
        case 11:
            obj->x = g_cam.scrollX + obj->ox;
            obj->y = g_cam.scrollY.v + obj->oy;
            break;
        case 12: {
            unsigned int v = obj->tgt->f_dc;
            int a0 = (v & 0xc) >> 2;
            int a1 = (v & 0x30) >> 4;
            if (a1 == *((unsigned char *)&g_sides[0].b28 + a0 * 0x249))
                FUN_00173260(a0, 6);
            break;
        }
        }
    }
    return 0x80;
}
