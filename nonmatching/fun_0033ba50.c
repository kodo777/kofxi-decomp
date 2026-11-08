/* NON-MATCHING best attempt: best 88.7%: only prologue scheduling differs (target: lw g_1dde8c8 then mult then lui/sh g_1dde8a8 store; ours hoists mult/sh earlier). Tried struct-array vs char-ptr indexing, store before/after load, index temp, short vs int loop var */
#include "symbols.h"

extern unsigned char g_9e9730;
extern short g_1dde8a8;
extern char g_1dde888;
extern unsigned short g_3d33f0[];
extern int FUN_0033c3d0(int a);
extern void FUN_0033bb30(int a);
extern void FUN_0033d070(int a);
extern void FUN_003059e0(void *a);

typedef struct { int pad; unsigned short h[0x4B0 / 2]; } Ent4B4;

/* FUN_0033ba50 0x33BA50, 224 bytes */
void FUN_0033ba50(int arg)
{
    int i;
    unsigned short v;
    unsigned short *p;

    int k = g_1dde8c8;
    v = ((Ent4B4 *)&g_9e8b10)[g_9e9730].h[k];
    g_1dde8a8 = 0;
    i = 0;
    if (v != 0 && FUN_0033c3d0(v) == 0) {
        p = g_3d33f0;
        for (; i < 15; i++, p++) {
            if ((v & 0xffff) & *p)
                break;
        }
    }
    g_1dde8a8 = i;
    g_1dde888 = 0;
    FUN_003059e0((void *)FUN_0033d070);
    scene_change(FUN_0033bb30, arg);
}
