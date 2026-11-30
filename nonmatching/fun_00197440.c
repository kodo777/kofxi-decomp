/* NON-MATCHING best attempt: best 95.7% (saved); retry opus 3 attempts: saved file now rebuilds at 87.3%; i,k,j,l order 87%; g_9bd140 store first 80.6%; da/db locals for a->fdc/b->fdc with i,k,j,l order 94.1% (gets dc loads+andi/srl i first right, still k/j s1/s2 swapped and andi 0x30 scheduling) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_testBoxOverlap FUN_00196ae0_shared_h
#define math_fabsf math_fabsf_shared_h
#include "symbols.h"
#undef actor_testBoxOverlap
#undef math_fabsf

typedef struct {
    char pad0[0x90];
    float f90;
    float f94;
    char pad98[0xdc - 0x98];
    unsigned int fdc;
    char pade0[0x350 - 0xe0];
    char b350[0x32];
    short h382[4][3];
} Obj974;

extern Obj974 *g_9bd140;
extern Obj974 *g_9bd0c0;
extern float g_9bd150;
extern float g_9bd158;
extern float g_9bd0d0;
extern float g_9bd0d8;
extern short g_9bd190;
extern float math_fabsf(float x);
extern short actor_testBoxOverlap(void *a, void *b, int c);
extern short FUN_00197620(void *a, void *b, short c);

/* FUN_00197440 0x197440, 480 bytes */
void FUN_00197440(Obj974 *a, Obj974 *b)
{
    int i, j, k, l;
    char *pa = a->b350;
    char *pb = b->b350;
    short r;
    int v;
    int m;
    int n;

    unsigned int da;
    unsigned int db;

    da = a->fdc;
    db = b->fdc;
    i =(da & 0xc) >> 2;
    k = (db & 0xc) >> 2;
    j = (da & 0x30) >> 4;
    l = (db & 0x30) >> 4;
    g_9bd140 = a;
    g_9bd158 = a->f90;
    g_9bd150 = a->f94;
    g_9bd0c0 = b;
    g_9bd0d8 = b->f90;
    g_9bd0d0 = b->f94;
    if (a->h382[k][l] == 0) {
        if (b->h382[i][j] == 0) {
            r = actor_testBoxOverlap(pa, pb, 0);
            if (r != -1) {
                v = FUN_00197620(a, b, math_fabsf(g_9bd190));
                v = v / 2;
                a->h382[k][l] = v;
                b->h382[i][j] = -v;
                m = j + i * 4;
                n = l + k * 4;
                g_9bcf50[m][n] = v;
                g_9bcf50[n][m] = -v;
            }
        }
    }
}
