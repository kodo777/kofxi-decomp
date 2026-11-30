#include "symbols.h"
extern void FUN_00197440(void *a, void *b, int c, int d);
#include "scene.h"

typedef struct {
    char pad0[0x8c];
    unsigned char b8c;
    float f90;
    float f94;
    char pad98[0x3a4 - 0x98];
    unsigned short h3a4;
} Obj97m;

typedef struct {
    char pad0[0x10];
    Obj97m *obj;
} Mem97m;

extern void *g_9bd0c0;
extern float g_9bd0d0;
extern float g_9bd0d8;
extern unsigned char g_9bd0e8;
extern void *g_9bd140;
extern void *g_9bd148;
extern float g_9bd150;
extern float g_9bd158;
extern unsigned char g_9bd168;

/* actor_runPushChecks 0x197290, 432 bytes */
/* desc: clears the push table, tests every pair of side members for body overlap and then applies the pushes */
void actor_runPushChecks(void)
{
    int i, j, k, l;
    Mem97m *m;
    Mem97m *n;
    Obj97m *o;
    Obj97m *p;
    Side *s;
    Side *t;

    actor_clearPushTable();
    for (i = 0; i < 4; i++) {
        s = &g_sides[i];
        for (j = 0; j < 3; j++) {
            m = (Mem97m *)s->memberPtr[j];
            if (m != 0) {
                o = m->obj;
                if (!(o->h3a4 & 0x38)) {
                    g_9bd148 = (char *)o + 0x314;
                    g_9bd140 = o;
                    g_9bd168 = o->b8c;
                    g_9bd158 = o->f90;
                    g_9bd150 = o->f94;
                    for (k = 0; k < 4; k++) {
                        t = &g_sides[k];
                        for (l = 0; l < 3; l++) {
                            n = (Mem97m *)t->memberPtr[l];
                            if (n != 0) {
                                p = n->obj;
                                if (m != n && !(p->h3a4 & 0x38)) {
                                    *(void **)&g_9bd0c8 = (char *)p + 0x314;
                                    g_9bd0c0 = p;
                                    g_9bd0e8 = p->b8c;
                                    g_9bd0d8 = p->f90;
                                    g_9bd0d0 = p->f94;
                                    FUN_00197440(o, p, i, k);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    actor_applyAllPushes();
}
