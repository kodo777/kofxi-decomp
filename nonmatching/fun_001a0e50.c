/* NON-MATCHING best attempt: best 98.4%: switch(case order ascending in source = descending compare); only the flag!=0 switch differs: target branches 0x10/0 to a shared 'li 2' body via beq+nop, ours emits beql with li in delay slot. Tried if-chain, desc/asc case order, int vs uchar t, u hoist */
#include "symbols.h"

/* FUN_001a0e50 0x1a0e50, 320 bytes */
void FUN_001a0e50(char *obj, int flag)
{
    int idx;
    Side *s;
    int t;
    int u;

    u = *(unsigned char *)(obj + 0x4ea);
    idx = 0;
    s = &g_sides[(*(unsigned *)(obj + 0xdc) & 0xc) >> 2];
    if (flag) {
        t = *(unsigned char *)(obj + 0x3ec);
        switch (t) {
        case 0x00:
        case 0x10: idx = 2; break;
        case 0x20: idx = 2; break;
        case 0x30: idx = 4; break;
        case 0x40: idx = 6; break;
        case 0x50: idx = 8; break;
        case 0x60: idx = 10; break;
        }
    } else {
        t = *(unsigned char *)(obj + 0x3ec);
        switch (t) {
        case 0x00:
        case 0x10:
        case 0x20:
            if (!(u & 3)) idx = 0;
            else idx = 1;
            break;
        case 0x30: idx = 3; break;
        case 0x40: idx = 5; break;
        case 0x50: idx = 7; break;
        case 0x60: idx = 9; break;
        }
    }
    s->vec[idx].a++;
    s->vec[idx].b = s->b07;
}
