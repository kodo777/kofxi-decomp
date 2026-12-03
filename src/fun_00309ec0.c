#include "symbols.h"
extern void FUN_00309e80(char *, int);

typedef struct S {
    char p0[0x30];
    char m30[0xE0];
    int f110, f114, f118;
    unsigned f11c;
    unsigned short *f120;
    char p124[0x17c - 0x124];
    int f17c;
    int *f180;
} S;
typedef struct A {
    char p0[0x10];
    S *s;
    char p14[0x20 - 0x14];
    char m20[0xB4 - 0x20];
    int fb4;
    char *fb8;
} A;

extern int g_1d320c0;
extern int stage_isBoxCulled(void *);

/* stage_drawMeshCulled48 0x309EC0, 720 bytes */
/* desc: Transforms and draws a mesh with 48-byte output vertices, skipping bounding boxes that are off screen. */
void stage_drawMeshCulled48(A *a)
{
    S *s = a->s;
    int v;
    unsigned r;
    int *p;
    char *dst;
    unsigned n, i;
    unsigned short *idx;
    if (s->f11c == 0) return;
    FUN_00103418(g_1d31f00, (void *)g_1d320c0, (char *)a + 0x20);
    if (*(unsigned *)((char *)a->s + 0x24) & 0x4000000)
        FUN_00103418(g_1d31f00, g_1d31f00, g_1d31ec0);
    if (s->f118 == 0 && stage_isBoxCulled(s->m30)) return;
    g_1d21e18 = g_1d21e18 + s->f11c;
    v = s->f118;
    if (!v) v = s->f114;
    idx = s->f120;
    FUN_00309ca0(g_1d21e50, g_1d31f00, v, s->f110);
    stage_uploadMeshTexture(s->f17c);
    p = s->f180;
    if (p) {
        n = s->f11c / 50;
        dst = a->fb8;
        if (s->f11c % 50) n++;
        for (i = 0; i < n - 1; i++) {
            if (s->f118 || !stage_isBoxCulled(p)) {
                stage_copyIndexedVerts48(dst, g_1d21e50, idx, 50);
                g_1d21e30 += 50;
            } else {
                FUN_00309e80(dst, 50);
            }
            p += 32;
            idx += 150;
            dst += 7200;
        }
        if (s->f118 || !stage_isBoxCulled(p)) {
            r = s->f11c % 50;
            if (r == 0) r = 50;
            stage_copyIndexedVerts48(dst, g_1d21e50, idx, r);
            g_1d21e30 += r;
        } else {
            r = s->f11c % 50;
            if (r == 0) r = 50;
            FUN_00309e80(dst, r);
        }
    } else {
        stage_copyIndexedVerts48(a->fb8, g_1d21e50, s->f120, s->f11c);
        g_1d21e30 = g_1d21e30 + s->f11c;
    }
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, (void *)a->fb4);
    g_1d21e10++;
}
