/* NON-MATCHING best attempt: best 81.7%: target loads g_1dfbe80 before g_3d4098, lwu arg to FUN_0034a7d0, s0 keeps &g_1dedddc0 base for count reload; tried char arithmetic, NameEnt array index, root ptr, unsigned long param */
#include "symbols.h"

extern int g_1dfbe80;
extern void FUN_0034a990(void);
extern void FUN_0034abe0(void);
extern int FUN_0034a7d0(unsigned long);
extern unsigned char FUN_0034a4e0(void *a);
extern void FUN_0020d6c0(void *dst, void *src);
extern void FUN_002099d0(void (*fn)(void));

typedef struct Grp {
    int pad0;
    int count;
    char pad8[0xdc];
    int n;
    char padE8[0x330 - 0xe8];
} Grp;
extern Grp g_1dedddc0;

/* best attempt (81.7%) used NameEnt{u8 used,val; u16 name[16]} indexed ((NameEnt*)g_3d4098)[g_1dfbe80] with Grp *root=&g_1dedddc0; loop i<root->count.
   Remaining: target loads g_1dfbe80 before g_3d4098, lwu for arg of FUN_0034a7d0, s0 keeps root base. */
#define E() (g_1dfbe80 * 0x22 + g_3d4098)

/* FUN_0034aa00 0x34AA00, 432 bytes */
void FUN_0034aa00(void)
{
    Grp *g = &g_1dedddc0;
    int i, j;
    char *it;
    for (i = 0; i < g_1dedddc0.count; i++, g++) {
        it = (char *)g;
        for (j = 0; j < g->n; j++, it += 0x94) {
            FUN_0020d6c0(E() + 2, it + 0x110);
            if (FUN_0034a7d0(g_1dfbe80) != 0) {
                if (*(unsigned short *)(E() + 2) != 0xffff) {
                    *E() = 1;
                    *(E() + 1) = FUN_0034a4e0(E() + 2);
                    g_1dfbe80++;
                }
            }
        }
    }
    if (g_1dfbe90 < 4) {
        g_1dfbe90++;
        FUN_002099d0(FUN_0034a990);
        return;
    }
    FUN_002099d0(FUN_0034abe0);
}
