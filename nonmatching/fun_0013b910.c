/* NON-MATCHING best attempt: best 95.7%: while(a<11) loop compiles with bottom test on s then slti (target jumps to head slti via bnezl s1); also 'a=1' flag emitted slti v0 not slti at at 0x13bac8. Tried while/break, continue, a=11 exit, reusing a as counter */
#include "symbols.h"

typedef struct Obj13b910 {
    char pad0[0xdc]; int fDC;
    char pad1[0xf7 - 0xe0]; unsigned char fF7;
    char pad2[0x208 - 0xf8]; unsigned char *f208;
    char pad3[0x210 - 0x20c]; unsigned char f210; unsigned char f211;
    char pad4[0x21c - 0x212]; unsigned char f21C;
    char pad5[0x226 - 0x21d]; short f226;
    char pad6[0x238 - 0x228]; unsigned f238; unsigned f23C; short pad240;
    short f242; short f244;
    char pad7[0x248 - 0x246]; short f248; short f24A;
    char pad8[0x25e - 0x24c]; unsigned char f25E;
    char pad9[0x48c - 0x25f]; unsigned f48C; unsigned f490; unsigned f494; unsigned f498;
} Obj13b910;

int FUN_0018a010(int);
void FUN_0013b890(Obj13b910 *);
int FUN_00336fe0(Obj13b910 *);
int FUN_003543f0(Obj13b910 *);
unsigned char FUN_0013d540(Obj13b910 *);
int cam_outcode(Obj13b910 *);
int FUN_0013bcf0(Obj13b910 *);
int FUN_0013be80(Obj13b910 *);
int FUN_0013f680(void);
void FUN_0013cb60(Obj13b910 *);
void FUN_0013bc90(Obj13b910 *);
void FUN_0013e9a0(Obj13b910 *);
void FUN_0013cc90(int, Obj13b910 *);
int FUN_0013cd10(int, Obj13b910 *);
void FUN_0013cee0(Obj13b910 *);

/* FUN_0013b910 0x13B910, 896 bytes */
int FUN_0013b910(Obj13b910 *o)
{
    int a, s;
    if (o == 0) return 0;
    if (!FUN_0018a010(o->fDC)) return 0;
    if (o->f498 & 0x40) {
        if (o->f25E != o->fF7) {
            FUN_0013b890(o);
            o->f25E = o->fF7;
        }
    }
    if (!FUN_00336fe0(o)) return 0;
    if (!FUN_003543f0(o)) return 0;
    a = 0;
    o->f242++;
    o->f23C &= ~0x10000;
    g_415cc0 = FUN_0013d540(o);
    if ((o->f494 & 1) || (o->f48C & 0x2000)) o->f238 |= 0x20;
    if (o->f494 & 1) {
        if (!(o->f23C & 0x40000)) {
            o->f208 = 0;
            o->f23C |= 0x40000;
        }
    } else {
        o->f23C &= ~0x40000;
    }
    if (o->f48C & 0x2000) {
        if (cam_outcode(o)) o->f208 = 0;
    }
    if (FUN_0013bcf0(o)) {
        o->f248 = 0;
        o->f24A = 0;
        return 0;
    }
    if (!(o->f238 & 0x40)) {
        if (FUN_0013be80(o)) {
            o->f248 = 0;
            o->f24A = 0;
            return 0;
        }
    }
    if (o->f242 >= 0x961) a = 1;
    if (o->f208 == 0) a = 1;
    else if (*o->f208 == 0xff) a = 1;
    if (a) {
        switch (o->f211) {
        case 0: {
            int v = FUN_0013f680();
            if (v < 0) v = 0;
            o->f210 = v;
            o->f211 = 1;
        }
        case 1:
            if (o->f210) {
                o->f210--;
                return 0;
            }
            o->f211 = 2;
        case 2:
            if (!(o->f490 & 2) || (o->f48C & 0x2000) || (o->f494 & 1) || (o->f494 & 0x200)) {
                FUN_0013cb60(o);
                FUN_0013bc90(o);
                break;
            }
            return 0;
        }
    }
    FUN_0013e9a0(o);
    a = 0;
    while (a < 11) {
        int r;
        s = 0;
        if (o->f208 == 0) o->f21C = 0xff;
        else o->f21C = *o->f208;
        FUN_0013cc90(o->f21C, o);
        r = FUN_0013cd10(o->f21C, o);
        if (r) {
            if (o->f208) {
                o->f208++;
                a++;
                if (r == 2) s = 1;
            }
            o->f226 = 0;
            o->f244 = o->f242;
            o->f242 = 0;
        }
        if (!s) break;
    }
    FUN_0013cee0(o);
    return 0;
}
