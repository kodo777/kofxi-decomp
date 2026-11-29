#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal307c60;
#pragma pack()

typedef struct N307c60 { struct N307c60 *f0; struct N307c60 *f4; struct N307c60 *f8; struct N307c60 *fc; unsigned char *data; char pad[0xac]; } N307c60;
typedef struct R307c60 {
    unsigned char type; char p0[0x10f];
    unsigned int f110, f114, f118, f11c, f120, f124, f128;
    char p1[0x14];
    unsigned int f140[3];
    char p4[4];
    unsigned int f150;
    char p2[4];
    unsigned int f158;
    char p3[0x24];
    unsigned int f180, f184;
} R307c60;

extern N307c60 *g_1d347a0; /* 0x1D347A0 */
extern N307c60 g_nodes307c60[]; /* 0x1D37890 */
extern N307c60 g_nodes2_307c60[]; /* 0x1D378A0 */
extern unsigned int g_1d21e00; /* 0x1D21E00 */
extern unsigned int g_1d21e20; /* 0x1D21E20 */

/* stage_parseObjectTree 0x307C60, 704 bytes */
/* desc: Builds the object node tree from the stage file hierarchy bytes and fixes up each object record's offsets. */
void stage_parseObjectTree(unsigned char **arg0)
{
    N307c60 *cur = g_nodes307c60;
    unsigned char *p = *arg0;
    unsigned int n = 1;
    unsigned int i;
    N307c60 *t;
    R307c60 *r;

    if (*p != 0xFF) {
        g_1d347a0 = cur;
    }
    while (*p != 0xFF) {
        if (*p == 1) {
            t = &g_nodes307c60[n++];
            cur->f8 = t;
            t->fc = cur;
            cur = cur->f8;
        }
        if (*p == 2) {
            t = &g_nodes307c60[n++];
            cur->f4 = t;
            t->f0 = cur;
            t->fc = cur->fc;
            cur = cur->f4;
        }
        if (*p == 0) {
            t = cur->f0;
            if (t != 0) {
                cur = t;
            } else {
                t = cur->fc;
                if (t != 0) {
                    cur = t;
                }
            }
        }
        p++;
    }
    g_nodes2_307c60[n].f0 = 0;
    p++;
    while ((unsigned int)p & 0xF) {
        p++;
    }
    if (n >= 470) {
        ((Unal307c60 *)0)->v = 1;
    }
    g_1d21e00 = n;
    g_1d21e20 = 0;
    if (*p != 0) {
        N307c60 *q = g_nodes307c60;
        do {
            r = (R307c60 *)p;
            q->data = p;
            q++;
#define FIX(x) if (x) x = (unsigned int)(p + x)
            FIX(r->f114);
            FIX(r->f118);
            FIX(r->f120);
            FIX(r->f124);
            FIX(r->f128);
            for (i = 0; i < 3; i++) {
                FIX(r->f140[i]);
            }
            FIX(r->f150);
            FIX(r->f158);
            FIX(r->f180);
            if (r->f110 > 0x1000) {
                ((Unal307c60 *)0)->v = 1;
            }
            g_1d21e20 = g_1d21e20 + r->f11c;
            p += r->f184;
        } while (*p != 0);
    }
    *arg0 = p + 4;
}
