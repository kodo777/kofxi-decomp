/* NON-MATCHING best attempt: best 99.6%: only register/load order differs in the 0x400 branch (w loaded into a0 before x, target srl a0/subu v1,v1,a0) and final FUN_00323820 arg load order (a1 before a3); tried unsigned casts, temps, negated form */
#include "symbols.h"

typedef struct {
    short x0;
    short y0;
    char pad0[8];
} Dummy327f10;

typedef struct {
    short p0, p1, p2;
    short x, y;
    short p5;
    unsigned short w, h;
} Rect327f10;

typedef struct {
    char pad0[12];
    short x;
    short y;
    char pad2[4];
    short x2;
    short y2;
    char pad1[0xcc - 0x18];
    unsigned short *start;
    unsigned short *pc;
    unsigned short flags;
    unsigned short f6;
    unsigned short a;
    unsigned short b;
    short c;
    unsigned short idx;
    unsigned short mode;
    short e2;
    short e4;
} Ctx327f10;

typedef struct {
    char pad0[12];
    unsigned char flag;
    char pad1[7];
    unsigned short cnt;
    short pad2;
} Ent327f10;

typedef struct {
    char pad[16];
    Ctx327f10 *ctx;
} Obj327f10;

extern Ent327f10 g_1dc9410[];
extern struct { unsigned short cnt; char p[22]; } g_1dc9424[];
extern struct { unsigned char flag; char p[23]; } g_1dc941c[];
extern int (*g_scriptOps[])(unsigned short *, Ctx327f10 *, void *);
extern Rect327f10 *FUN_00321f90(int a, int b);
extern unsigned short *FUN_00327ca0(unsigned short a, unsigned short b, int c);
extern void FUN_00322b40(Ent327f10 *p);
extern void FUN_00323820(int a, short x, short y, int c);
extern void FUN_00324260(Ctx327f10 *c);
extern void FUN_00324e30(Ctx327f10 *c);
extern void FUN_00327240(Ctx327f10 *c);
extern void FUN_001a0560(void);

/* FUN_00327f10 0x327F10, 816 bytes */
void FUN_00327f10(Obj327f10 *obj)
{
    Ctx327f10 *c = obj->ctx;
    unsigned short *pc;
    unsigned short *prev;
    unsigned short op;
    int r;

    if (c->flags & 0x40) {
        FUN_00155ca0();
        return;
    }
    if (c->flags & 0x20) {
        FUN_00322b40(&g_1dc9410[c->idx]);
        FUN_00155ca0(obj);
        return;
    }
    if (c->mode == 2 && (g_92f348 & 0x20)) {
        c->flags &= 0xfff7;
    } else {
        g_1dc9424[c->idx].cnt++;
        c->flags |= 8;
        if (c->flags & 4) {
            c->pc = c->start =FUN_00327ca0(c->b, c->a, c->c);
            c->flags &= 0xfffb;
            c->f6 = 0;
        }
        pc = c->pc;
        for (;;) {
            op = *pc;
            prev = pc;
            pc++;
            if (op == 0xffff) {
                break;
            }
            if ((op & 0xf000) == 0xa000) {
                op &= 0xfff;
            } else {
                FUN_001a0560();
            }
            r = g_scriptOps[op](pc, c, obj);
            if ((r & 0xff00) == 0x100) {
                pc = prev;
                break;
            } else if ((r & 0xff00) == 0x400) {
                pc += r & 0xff;
                break;
            } else if ((r & 0xff00) == 0x1000) {
                pc = prev;
                break;
            } else if ((r & 0xff00) == 0x800) {
                pc = c->start;
                break;
            }
            pc += r & 0xff;
            if ((r & 0xff00) == 0x200) {
                c->flags |= 0x20;
                break;
            }
        }
        c->pc = pc;
        if (c->c == 1 && (g_92f348 & 2)) {
            return;
        }
    }
    if (g_1dc941c[c->idx].flag & 1) {
        unsigned short fl = c->flags;
        if (fl & 0x80) {
            FUN_00327240(c);
        } else if (fl & 0x100) {
            FUN_00324260(c);
        } else if (fl & 0x200) {
            FUN_00324e30(c);
        } else if (fl & 0x400) {
            Rect327f10 *rc = FUN_00321f90(c->e4, c->c);
            c->x2 = -((unsigned)rc->w >> 1) + c->x;
            c->y2 = -((unsigned)rc->h >> 1) + c->y;
            rc = FUN_00321f90(c->b, c->c);
            c->x2 = c->x2 + rc->x;
            c->y2 = c->y2 + rc->y;
            FUN_00323820(c->e4, c->x2, c->y2, c->c);
        }
    }
}
