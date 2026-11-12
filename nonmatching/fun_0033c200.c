/* NON-MATCHING best attempt: best 99.5%: only register allocation differs (target keeps a&0xffff in t0, ours a1); tried decl order, unsigned short f, extra locals; structure (switch ascending inside if(m), per-arm call, inline y) matches */
#include "symbols.h"

extern void FUN_00302ae0();
extern char D_3D3158[];
extern char D_3D3164[];
extern char D_3D32E4[];
extern char D_3D30B0[];

/* FUN_0033c200 0x33C200, 464 bytes */
void FUN_0033c200(unsigned int a, int b, int c, int d)
{
    unsigned int lo = a & 0xff;
    unsigned int f = a & 0xffff;
    unsigned int x;
    unsigned short i;
    if (lo != 0 && (f & 0x3f00)) {
        FUN_00302ae0(D_3D3158);
        return;
    }
    if (lo != 0) {
        x = f & 1;
        if (x && (f & 8)) i = 1;
        else if ((f & 2) && (f & 8)) i = 3;
        else if ((f & 2) && (f & 4)) i = 5;
        else if (x && (f & 4)) i = 7;
        else if (x) i = 0;
        else {
            if (f & 8) i = 2;
            else if (f & 2) i = 4;
            else if (f & 4) i = 6;
            else i = 15;
        }
        FUN_00302ae0(D_3D30B0 + i * 12);
    } else {
        unsigned int m = f & 0x3f00;
        if (m != 0) {
            switch (m) {
            case 0x100: i = 9; break;
            case 0x200: i = 11; break;
            case 0x400: i = 8; break;
            case 0x800: i = 10; break;
            case 0x1000: i = 13; break;
            case 0x2000: i = 12; break;
            default: i = 14; break;
            }
            FUN_00302ae0(D_3D30B0 + i * 12);
        } else if (d == 0) {
            FUN_00302ae0(D_3D3164);
        } else {
            FUN_00302ae0(D_3D32E4);
        }
    }
}
