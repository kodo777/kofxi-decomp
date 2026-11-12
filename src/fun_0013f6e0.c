#include "symbols.h"

extern int FUN_0013d4c0(int a);
extern int FUN_0013d510(int a, int i);
extern int FUN_0013f600(int a, void *o);
extern Fn141910 g_35dd60[];

typedef struct Obj13f6e0 {
    char           pad000[0x208];
    int            i208;
    char           pad20c[0x22c - 0x20c];
    short          s22c;
    char           pad22e[0x230 - 0x22e];
    unsigned char *p230;
    char           pad234[0x238 - 0x234];
    int            flags238;
    char           pad23c[0x250 - 0x23c];
    unsigned char *p250;
    char           pad254[0x25c - 0x254];
    unsigned char  c25c;
} Obj13f6e0;

/* FUN_0013f6e0 0x13F6E0, 448 bytes */
int FUN_0013f6e0(Obj13f6e0 *o)
{
    int s0;
    int r;

    if (!(o->flags238 & 0x8000)) {
        o->flags238 |= 0x8000;
        o->p250 = (unsigned char *)(o->i208 + 1);
        if (o->p250 == 0) {
            return -1;
        }
        o->s22c = 0;
        o->c25c = 0;
    }
    do {
        if (o->c25c > 10) {
            return -1;
        }
        s0 = FUN_0013d4c0(*o->p250);
        r = FUN_0013d510(*o->p250, s0);
        switch (s0) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 9:
        case 10:
            o->p230 = o->p250;
            return s0;
        case 8:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            if (((int (*)(int, void *))g_35dd60[s0])(r, o)) {
                o->p250++;
                o->c25c++;
                continue;
            }
            if (s0 == 12) {
                o->i208 = 0;
            }
            goto dflt;
        case 7:
            o->flags238 |= 0x10000;
            if (FUN_0013f600(r, o)) {
                return -1;
            }
            o->p250++;
            o->c25c++;
            continue;
        default:
        dflt:
            if (*o->p250 == 0xfe) {
                o->p250++;
                o->c25c++;
                continue;
            }
            return -1;
        }
    } while (*o->p250 != 0xff);
    return -1;
}
