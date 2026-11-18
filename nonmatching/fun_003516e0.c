/* NON-MATCHING best attempt: best 99.9%: stack layout solved for buffers: CW gives >=16-byte locals 16-byte alignment and places them below the small slots regardless of decl order/type (int[8], struct, block-scoped idx all tried), so separate char[32] locals can never sit at 0x48/0x68; one frame struct {int pad[2]; int idx[4]; char buf2[32]; char buf1[32]; u8 buf3[8]} at 0x30 puts buf1/buf2/buf3 exactly right. Remaining: idx loop pointer is struct base 0x30 with sw 8(v1) (target addiu v1,sp,0x38; sw 0(v1)) and addu v0,a4,v0 operand order at &a->member[idx[..]] (idx+a->member made no change). Next: explicit int *p = w.idx store pointer, or a struct shape whose idx is at offset 0 yet lands at 0x38 */
#include "symbols.h"

extern void FUN_00350dc0(void);
extern void FUN_00127120(void *dst, void *src, int n);
extern int FUN_002ed460(void *p, int n);
extern int FUN_002ed2f0(void *p, int n, void *a, unsigned char *b);
extern void FUN_002099d0(void (*fn)(int));
extern void scene_LeaderSelect(int);
extern int g_1dfbe80;
extern int g_1dfbe84;
extern int g_1dfbe88;
extern char D_9BF240[];
extern char D_9E7EE0[];

/* FUN_003516e0 0x3516E0, 608 bytes */
void FUN_003516e0(void)
{
    Side *a;
    Side *b;
    struct {
        int pad[2];
        int idx[4];
        char buf2[32];
        char buf1[32];
        unsigned char buf3[8];
    } w;
    int i, n, t;
    int sel;
    int k;
    SideMember *m;

    FUN_00350dc0();
    a = &g_sides[g_9e9490];
    b = &g_sides[g_9e9488];
    if (g_1dfbe80 != 0) {
        n = 0;
        for (i = 0; i < 3; i++) {
            if (a->member[i].m05 >= 12) {
                w.idx[n++] = i;
            }
        }
        m = &a->member[w.idx[(unsigned int)g_1dfbe84 >> 4]];
        t = (unsigned char)(m->m05 - 12);
        FUN_00127120(w.buf1, D_9BF240 + (m->charaId << 10) + ((t << 8) + ((g_1dfbe84 & 15) << 4)) * 2, 32);
        if (FUN_002ed460(w.buf1, 32) != 0) {
            g_1dfbe80 = g_1dfbe80 - 1;
            g_1dfbe84 = g_1dfbe84 + 1;
        }
    }
    if (g_1dfbe88 != 0) {
        n = 0;
        for (i = 0; i < 3; i++) {
            if (b->member[i].m05 >= 12) {
                w.idx[n++] = i;
            }
        }
        sel = w.idx[(unsigned int)*(int *)&g_1dfbe8c >> 4];
        k = *(int *)&g_1dfbe8c & 15;
        if (FUN_002ed2f0(w.buf2, 32, w.buf3, &w.buf3[7]) != 0 && w.buf3[7] != g_9e9490) {
            FUN_00127120(D_9E7EE0 + (sel << 10) + (k << 5), w.buf2, 32);
            g_1dfbe88 = g_1dfbe88 - 1;
            *(int *)&g_1dfbe8c = *(int *)&g_1dfbe8c + 1;
        }
    }
    if (g_1dfbe80 == 0 && g_1dfbe88 == 0) {
        FUN_002099d0(scene_LeaderSelect);
    }
}
