/* NON-MATCHING best attempt: best 98.9%: on top of the earlier switch/side-branch shape: n-1 written in each arm (n = b + tbl[i*3+2] - 1 / n = b - 1; fixes the duplicated addiu -1, 97.5->97.9), B7 > 99 instead of 100 <= B7 (slti at, 98.0), int flags = 0 as an initialised declaration with p/side/s/flags all declared before the int tbl[33] initialiser (move s3,zero in the prologue, 98.0->98.9 together with tbl[i*3+k] indexing instead of an e += 3 pointer; the loop init order now matches). Remaining: loop registers only (target i=a1, vec ptr=a0, tbl ptr=v1, temps a2/a3; ours a3/a2/a1, temps v1/a0) plus the dsll32/dsra32 16 re-extend of vec[i].a before the >= 2 test (a (short) cast was a no-op; a short local had no extend either). opt_repositioncode pragma: same length but moves the B7==2 block to the end of the function (objdiff 0%), dropped. Untried: SideVec *v pointer local, int/short local for a with other decl positions, do-while loop */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define hud_syncComboTaskPause FUN_001924d0_shared_h
#define side_clearBonusCounters FUN_0019fe60_shared_h
#define side_addI44 side_addI44_shared_h
#include "symbols.h"
#undef hud_syncComboTaskPause
#undef side_clearBonusCounters
#undef side_addI44

extern void hud_syncComboTaskPause(unsigned char *p);
extern int director_isCtrlDone(int a, int b);
extern void side_clearBonusCounters(int side);
extern void side_addI44(int side, int n);

typedef struct Task192710 { int pad[4]; unsigned char *p; } Task192710;

#define B7 (*(unsigned char *)((char *)&g_sides[0].b07 + side * 0x248))
#define B8 (*(unsigned char *)((char *)&g_sides[0].b08 + side * 0x248))
#define B9 (*(unsigned char *)((char *)&g_sides[0].b09 + side * 0x248))

/* hud_hitComboTask 0x192710, 1616 bytes */
void hud_hitComboTask(Task192710 *t)
{
    unsigned char *p;
    int side;
    Side *s;
    int flags = 0;
    int tbl[33] = {
        300, 200, 0, 600, 500, 0, 0, 0, 0, 1000, 600, 0,
        1000, 600, 0, 2000, 800, 0, 4000, 800, 0, 5000, 1000, 2,
        6000, 1500, 2, 8000, 2000, 3, 9000, 2500, 3
    };

    p = t->p;
    side = p[0];
    s = &g_sides[side];

    if (B7 == 2 && B8 == 1) {
        if (B7 > 99) B7 = 99;
        B9 = B7;
        p[1] = 0;
    } else if (B7 >= 3 && B7 != B8) {
        if (B7 > 99) B7 = 99;
        B9 = B7;
        if (p[1] != 0 && p[1] != 1) {
            p[1] = 16;
            flags = 1;
            if ((B7 / 10) % 10 != (B8 / 10) % 10) flags |= 2;
        }
    } else if (B7 == 0 && B8 >= 2) {
        B9 = B8;
        if (p[1] == 0x12) p[1] = 0x20;
    } else if (B7 == 0 && p[1] == 0x12) {
        p[1] = 0x20;
    }

    if (B7 == 0 && (int)B8 >= 0) {
        int sum = 0;
        int i;
        for (i = 0; i < 11; i++) {
            if (s->vec[i].a != 0) {
                sum += tbl[i * 3];
                if (s->vec[i].a >= 2) {
                    int n;
                    if (s->vec[i].c != 0) n = s->vec[i].b + tbl[i * 3 + 2] - 1;
                    else n = s->vec[i].b - 1;
                    sum += n * tbl[i * 3 + 1];
                }
            }
        }
        if (sum != 0) {
            side_addI44(side, sum);
            s->i48 = sum;
            side_clearBonusCounters(side);
        }
    }

    switch (p[1]) {
    case 0:
        if (side != 0) {
            director_createCtrlTask(0x20, 1, 2);
            p[2] = 0x20;
        } else {
            director_createCtrlTask(0x19, 1, 2);
            p[2] = 0x19;
        }
        p[1] = 1;
    case 1:
        hud_syncComboTaskPause(p);
        if (director_isCtrlDone(p[2], 2) != 0) p[1] = 0x10;
        break;
    case 0x10:
        if (side != 0) {
            director_createCtrlTask(0x24, 1, 2);
            director_createCtrlTask(0x1f, 1, 2);
            if (flags & 2) director_createCtrlTask(0x22, 1, 2);
            p[2] = 0x1f;
        } else {
            director_createCtrlTask(0x23, 1, 2);
            director_createCtrlTask(0x18, 1, 2);
            if (flags & 2) director_createCtrlTask(0x1b, 1, 2);
            p[2] = 0x18;
        }
        p[1] = 0x11;
    case 0x11:
        hud_syncComboTaskPause(p);
        if (director_isCtrlDone(p[2], 2) != 0) p[1] = 0x12;
        break;
    case 0x12:
        hud_syncComboTaskPause(p);
        break;
    case 0x20:
        if (side != 0) {
            director_createCtrlTask(0x21, 1, 2);
            p[2] = 0x21;
        } else {
            director_createCtrlTask(0x1a, 1, 2);
            p[2] = 0x1a;
        }
        p[1] = 0x21;
    case 0x21:
        hud_syncComboTaskPause(p);
        if (director_isCtrlDone(p[2], 2) != 0) p[1] = 0x30;
        break;
    case 0x30:
        if (B9 >= 30) {
            if (side != 0) {
                director_createCtrlTask(0x1d, 1, 2);
                p[2] = 0x1d;
            } else {
                director_createCtrlTask(0x16, 1, 2);
                p[2] = 0x16;
            }
        } else if (B9 >= 20) {
            if (side != 0) {
                director_createCtrlTask(0x1c, 1, 2);
                p[2] = 0x1c;
            } else {
                director_createCtrlTask(0x15, 1, 2);
                p[2] = 0x15;
            }
        } else if (B9 >= 10) {
            if (side != 0) {
                director_createCtrlTask(0x1e, 1, 2);
                p[2] = 0x1e;
            } else {
                director_createCtrlTask(0x17, 1, 2);
                p[2] = 0x17;
            }
        }
        p[1] = 0x31;
    case 0x31:
        hud_syncComboTaskPause(p);
        if (director_isCtrlDone(p[2], 2) != 0) p[1] = 0x40;
        break;
    case 0x40:
        break;
    case 0x50:
        break;
    }
    B8 = B7;
}
