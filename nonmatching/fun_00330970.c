/* NON-MATCHING best attempt: best 99.0%: only the s-register rotation differs (target p=s3,c=s2,sext c=s1,b=s0; ours p=s1,c=s3,sext c=s2). Cause per colorsolve: p is replaced by its load temp (n41, numbered after c n34 and the sext temp @83 n40), it must be numbered before c. Tried this round, by explain, all with the same 41 differing words: opt_propagation off (p still a temp, n45); opt_returnloopdepthinstatementvalue on (the pragma of the next function 0x330D40) with locals declared b,sy,c,p. Worse: short b,c with c passed directly and p = (Slot *)a[4] (c dead across calls, goes to v1, 240 words not 242; p still a temp n40). Not tried: a source form giving p a second definition so its variable survives; reading the kept pcode log build/explain/fun_00330970/diag.log for the pass that replaces p. A full match will also need --rodata for the jump table at 0x404670 (18 entries, so probably 0x404670 0x4046B8, unverified) */
#include "symbols.h"
#include "perm.h"

extern char s_3d189c[], s_3d18a8[], s_3d18b4[], s_3d18c0[], s_3d18cc[], s_3d18d8[], s_3d18e4[];
extern void gfx_drawUiPartZ(void *, int, int, int);
extern void FUN_00352ee0(int, int);

typedef struct {
    char pad0;
    signed char st;
    short b;
    short c;
} Slot;

typedef struct {
    char pad[16];
    Slot *p;
} Arg;

/* FUN_00330970 0x330970, 976 bytes */
void FUN_00330970(Arg *a)
{
    short b;
    short sy;
    int c;
    Slot *p;

    /* PERM region: s-register rotation p/c/b: p's load temp must be numbered before c */
    PERM_RANDOMIZE(
    p = a->p;
    b = p->b;
    c = p->c;
    )
    switch (p->st) {
    case 0:
        if (g_1dde818 == 1) {
            c = (short)(c + 6);
            if (c >= 16) {
                c = 16;
                g_1dde810 |= 1;
                p->st++;
            }
        }
        break;
    case 1:
        if (g_gameMode == 8) {
            switch (g_1dde818) {
            case 3: case 4: case 5: case 7:
                p->st++;
                break;
            }
        } else {
            switch (g_1dde820) {
            case 15: case 16: case 17: case 18:
                if (g_1dde818 >= 9)
                    p->st++;
                break;
            case 19:
                if (g_1dde818 == 9) {
                    p->st++;
                } else if (g_1dde818 >= 10) {
                    task_destroy(a);
                    return;
                }
                break;
            default:
                if (g_1dde818 >= 3)
                    p->st++;
                break;
            }
        }
        break;
    case 2:
        c = (short)(c - 6);
        if (c < -63) {
            g_1dde810 |= 1;
            task_destroy(a);
            return;
        }
        break;
    }
    p->b = b;
    sy = c;
    p->c = c;
    gfx_drawUiPartZ(s_3d189c, p->b, sy, -22457);
    if (g_gameMode == 8) {
        gfx_drawUiPartZ(s_3d189c, p->b, sy, -22457);
        gfx_drawUiPartZ(s_3d18e4, b + 64, sy, -22457);
        gfx_drawUiPartZ(s_3d18a8, b + 288, sy, -22457);
    } else if (g_gameMode == 7) {
        FUN_00352ee0(b, (short)c);
    } else {
        gfx_drawUiPartZ(s_3d189c, p->b, sy, -22457);
        switch (g_1dde820) {
        case 0:
            gfx_drawUiPartZ(s_3d18b4, b + 64, sy, -22457);
            break;
        case 1: case 2: case 3: case 4: case 5: case 13:
            gfx_drawUiPartZ(s_3d18c0, b + 64, sy, -22457);
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            gfx_drawUiPartZ(s_3d18d8, b + 64, sy, -22457);
            break;
        case 14: case 15: case 16: case 17:
            gfx_drawUiPartZ(s_3d18cc, b + 64, sy, -22457);
            break;
        }
        gfx_drawUiPartZ(s_3d18a8, b + 288, sy, -22457);
    }
}
