/* NON-MATCHING best attempt: best 98.6%: instruction-identical (288 bytes), only register allocation differs (target uses n32 t0-t3 for off/base/byteoff/ptr, ours a4-a7); tried for/do-while, g_9bdb55 guard, off var recompute, decl order */
#include "symbols.h"

typedef struct SlotInner { unsigned char pad[0xF6]; unsigned char v; } SlotInner;
typedef struct SlotObj { unsigned char pad[0x10]; SlotInner *inner; } SlotObj;
typedef struct SlotSide { unsigned char pad[5]; unsigned char cnt; unsigned char pad2[0x6c - 6]; SlotObj *a[3]; SlotObj *b[3]; unsigned char pad3[0x248 - 0x84]; } SlotSide;

#define SIDES ((SlotSide *)g_sides)

/* FUN_0017d830 0x17d830, 288 bytes */
void FUN_0017d830(unsigned char *arg0)
{
    int i = 0;
    int off = *arg0 * 0x248;
    int n = g_9bdb55[off];
    if (n > 0) {
        do {
            SlotObj *o = ((SlotSide *)((char *)g_sides + off))->a[i];
            if (o != 0) {
                SlotInner *p = o->inner;
                if (p->v != 0xFF) {
                    arg0[0xd + i] = p->v;
                    p->v = 0xFF;
                }
            }
            i++;
            off = *arg0 * 0x248;
            n = ((SlotSide *)((char *)g_sides + off))->cnt;
        } while (i < n);
    }
    i = 0;
    if (n > 0) {
        do {
            SlotObj *o = ((SlotSide *)((char *)g_sides + off))->b[i];
            if (o != 0) {
                SlotInner *p = o->inner;
                if (p->v != 0xFF) {
                    arg0[0x10 + i] = p->v;
                    p->v = 0xFF;
                }
            }
            i++;
            off = *arg0 * 0x248;
        } while (i < ((SlotSide *)((char *)g_sides + off))->cnt);
    }
}
