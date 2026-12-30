/* CodeWarrior: this caller's gfx_queueMesTextDraw prototype takes the depth float last (f12 either way; it fixes the order
   the arguments are loaded in, and the definition's order does not match). The port passes arguments on the i686 stack in
   order, so it calls in the definition's order (census decl-order). Temporary: docs/PORT.md 'Temporary port arrangements' */
#ifdef __MWERKS__
#define gfx_queueMesTextDraw gfx_queueMesTextDraw_funcs
#endif
/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bd530 g_9bd530_shared_h
#define g_9bd500 g_9bd500_shared_h
#define task_destroy task_destroy_shared_h
#define g_9bd580 g_9bd580_shared_h
#include "symbols.h"
#include "port.h"
#undef g_9bd530
#undef g_9bd500
#undef task_destroy
#undef g_9bd580
PORT_DUAL_DECL("gfx_queueMesTextDraw: depth last for CodeWarrior, the definition's order (depth first) for the port")
#ifdef __MWERKS__
#undef gfx_queueMesTextDraw
void gfx_queueMesTextDraw(int, int, int, float);
#define MESTEXT(z, a, b, c) gfx_queueMesTextDraw(a, b, c, z)
#else
#define MESTEXT(z, a, b, c) gfx_queueMesTextDraw(z, a, b, c)
#endif

typedef struct {
    float f00;
    int i04;
    unsigned char b08;
    char unk9[3];
    struct Cut19adf0 *cut;
    unsigned int *tbl;
    void *p14;
} Font19adf0;
typedef struct Cut19adf0 {
    short h00;
    short h02;
    short h04;
} Cut19adf0;
typedef struct Task19adf0 {
    int unk[4];
    void *work;
    char unk20[8];
    struct Task19adf0 *t28;
} Task19adf0;
typedef struct {
    unsigned short code;
    short x;
    short y;
    unsigned char b06;
    unsigned char b07;
    float f08;
} Glyph19adf0;
typedef struct {
    short h00;
    short h02;
    short h04;
    short h06;
    short h08;
    short h0a;
    int i0c;
    int i10;
    int i14;
    int i18;
    unsigned char b1c;
    char b1d;
    short h1e;
    short h20;
    short h22;
    short h24;
    short h26;
    int i28;
    float f2c;
    short h30;
    short clip[4];
    short h3a;
    Glyph19adf0 glyph[1];
} Messw19adf0;
typedef struct {
    unsigned int i00;
} Screen19adf0;
extern Screen19adf0 g_9bae00;
extern Font19adf0 g_9bd500;
typedef struct {
    char unk0[184];
    unsigned int ib8;
} Waiter19adf0;
void task_destroy(Task19adf0 *t);
extern struct { int unk0[2]; int i08; } *g_9bd530;
extern float g_9bd580;

void FUN_0019aed0(Task19adf0 *t);

/* gfx_mesTextTask 0x19ADF0, 2416 bytes */
/* desc: First state of the message text task: sets the default speed, scale, line height and clip box, then changes to the state
 * that runs the message codes. */
void gfx_mesTextTask(Task19adf0 *t)
{
    Messw19adf0 *w;
    Font19adf0 *f;
    Screen19adf0 *k;
    Cut19adf0 *c;
    int u;

    w = t->work;
    w->i28 = 0;
    w->h08 = w->h04 = w->h00;
    w->h0a = w->h06 = w->h02;
    w->b1c = 7;
    w->b1d = 0;
    w->f2c = 1.0f;
    w->h20 = 0;
    w->h1e = 2;
    w->h22 = 2;
    w->h24 = 0;
    w->h30 = 24;
    w->h3a = 0;
    w->i0c = w->i10 = 0;
    w->i14 = w->i18 = 0;
    w->clip[0] = 0;
    w->clip[1] = 0;
    w->clip[2] = 640;
    w->clip[3] = 480;
    f = &g_9bd500;
    c = f->cut;
    if (c->h04 != 24) {
        w->h1e >>= 1;
        w->h22 >>= 1;
    }
    k = &g_9bae00;
    k->i00 &= ~0x8000;
    k->i00 &= ~0x80000000;
    k->i00 &= ~0x80000000;
    scene_change((SceneFn)FUN_0019aed0, (int)t);
}

/* FUN_0019aed0 0x19AED0 */
void FUN_0019aed0(Task19adf0 *t)
{
    Messw19adf0 *w;
    Glyph19adf0 *ch;
    int i;
    int gone;
    unsigned short *msg;
    Cut19adf0 *cut;
    Font19adf0 *f;
    Waiter19adf0 *wt;
    unsigned int *tbl;
    Screen19adf0 *k;
    int go;
    short j;
    short width;
    unsigned short code;
    unsigned short n;

    w = t->work;
    f = &g_9bd500;
    k = &g_9bae00;
    if (k->i00 & 0x8000) {
        w->h20 = 0;
        w->h1e = 0;
    }
    switch (w->b1d) {
    case 0:
        do {
            ch = &w->glyph[w->i28];
            cut = f->cut;
            tbl = f->tbl;
            i = tbl[w->h26] >> 1;
            msg = (unsigned short *)f->tbl + i;
            ch->code = msg[w->h24];
            switch (ch->code & 0xF000) {
            case 0:
                ch->x = w->h00;
                ch->y = w->h02;
                ch->b06 = w->b1c;
                ch->b07 = f->b08;
                ch->f08 = w->f2c;
                w->h00 += cut[ch->code].h04 * w->f2c;
                w->h24++;
                w->i28++;
                w->h20 = w->h1e;
                if (w->h20) {
                    f->b08 |= 1;
                    w->b1d = 1;
                }
                break;
            case 0x1000:
                f->b08 |= 1;
                w->b1d = 2;
                break;
            case 0x2000:
                w->h00 = w->h04;
                w->h02 += w->h30;
                w->h24++;
                if (w->h3a & 3) {
                    j = w->h24;
                    n = 0;
                    go = 1;
                    while (go) {
                        code = msg[j];
                        switch (code & 0xF000) {
                        case 0:
                            n++;
                            j++;
                            break;
                        case 0x2000:
                        case 0x1000:
                        case 0x3000:
                            go = 0;
                            break;
                        default:
                            j++;
                            break;
                        }
                    }
                    if (w->h3a & 2) {
                        width = w->h30 / 2;
                    } else {
                        width = w->h30;
                    }
                    w->h00 = w->clip[0] + w->clip[2] / 2 - n * width / 2;
                }
                break;
            case 0x3000:
                w->h00 = w->h04;
                w->h02 = w->h06;
                w->i28 = 0;
                w->h24++;
                break;
            case 0x4000:
                w->b1c = ch->code;
                w->h24++;
                break;
            case 0x5000:
                w->h1e = ch->code & 0xFFF;
                w->h24++;
                break;
            case 0x6000:
                w->h20 = ch->code & 0xFFF;
                w->h24++;
                f->b08 |= 1;
                w->b1d = 1;
                break;
            case 0x7000:
                f->b08 &= ~2;
                if (ch->code & 1) {
                    f->b08 |= 2;
                }
                w->h24++;
                break;
            case 0x8000:
                w->h24++;
                w->h00 = w->h04 = ch->code & 0xFFF;
                w->h02 = w->h06 = msg[w->h24++];
                break;
            case 0x9000:
                w->f2c = ch->code & 15;
                w->h24++;
                break;
            case 0xA000:
                if (ch->code & 1) {
                    w->b1c = 7;
                }
                if (ch->code & 2) {
                    w->h1e = w->h22;
                }
                if (ch->code & 4) {
                    f->b08 &= ~2;
                }
                if (ch->b07 & 8) {
                    w->f2c = 1.0f;
                }
                if (ch->b07 & 16) {
                    w->h00 = w->h04 = w->h08;
                    w->h02 = w->h06 = w->h0a;
                }
                w->h24++;
                break;
            case 0xB000:
                w->h24++;
                break;
            case 0xC000:
                w->h22 = ch->code & 0xFFF;
                w->h1e = w->h22;
                w->h24++;
                break;
            case 0xD000:
                j = w->h24;
                j++;
                n = 0;
                go = 1;
                while (go) {
                    code = msg[j];
                    switch (code & 0xF000) {
                    case 0:
                        n++;
                        j++;
                        break;
                    case 0x2000:
                    case 0x1000:
                    case 0x3000:
                        go = 0;
                        break;
                    default:
                        j++;
                        break;
                    }
                }
                if (ch->code & 1) {
                    width = w->h30 / 2;
                    w->h3a |= 2;
                } else {
                    width = w->h30;
                    w->h3a |= 1;
                }
                w->h00 = w->clip[0] + w->clip[2] / 2 - n * width / 2;
                w->h24++;
                break;
            case 0xE000:
                k->i00 |= 0x10000;
                w->h24++;
                break;
            }
        } while (!(f->b08 & 1));
        break;
    case 1:
        w->h20--;
        if (w->h20 <= 0) {
            w->b1d = 0;
            f->b08 &= ~1;
        }
        break;
    case 2:
        if (t->t28) {
            wt = t->t28->work;
            wt->ib8 |= 2;
            w->b1d = 3;
        }
        k->i00 |= 0x80000000;
        break;
    case 3:
        break;
    }
    MESTEXT(g_9bd580, g_9bd530->i08, w->i28, (int)t);
    gone = 0;
    if (w->i0c) {
        if (w->i0c > 0) {
            if (w->h00 + (w->i0c >> 16) > w->clip[0] + w->clip[2] + w->h30) {
                gone = 1;
            }
        } else {
            if (w->h00 + (w->i0c >> 16) < w->clip[0] - w->h30) {
                gone = 1;
            }
        }
    }
    if (w->i10) {
        if (w->i10 > 0) {
            if (w->h02 + (w->i10 >> 16) > w->clip[1] + w->clip[3]) {
                gone = 1;
            }
        } else {
            if (w->h02 + (w->i10 >> 16) < w->clip[1] - w->h30) {
                gone = 1;
            }
        }
    }
    if (gone) {
        task_destroy(t);
    }
    w->i0c += w->i14;
    w->i10 += w->i18;
}
