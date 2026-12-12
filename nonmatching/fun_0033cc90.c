/* NON-MATCHING best attempt: best 84.2% (saved attempt kept). Parked retry 2026-11-26, all worse: optsweep hint '#pragma opt_dead_code off' 73.9% (808 bytes, regs shift, g_1d509c0 still CSE'd); '#pragma opt_common_subs off' 55.2% (940 bytes); case 6 'if(s) p=(char*)g_1d509c0+0xE612; else p=(char*)g_1d509c0;' 81.3% (folds to lui/addiu g_1d509c0+0xe612, CSE into s0 remains). Target: s0=m, s1=s*1204, s2=s, s3=e; in case 10 f reuses s0 and d s3. g_1d509c0 (int[]) address still rematerialised per use in target; untried: different decl type for g_1d509c0 or file_loadDataSync arg type */
#include "symbols.h"
#include "../include/scene.h"

extern unsigned char g_9e9730;
extern unsigned char g_9e9740;
extern unsigned char g_9e95c0;
extern char g_9cb290[];
extern int g_1dde8b0;
extern char g_9e8b11, g_9e8b12, g_9e8b14, g_9e8af2, g_9e8af4;
extern char s_404e70[], s_404e80[];
extern void practice_deleteInputAtCursor(void);
extern void FUN_00127120(void *dst, void *src, int n);

/* practice_updateCommandRecord 0x33CC90, 816 bytes */
void practice_updateCommandRecord(int a)
{
    int m;
    int s;
    char *e;
    unsigned short *d;
    char *f;
    char *p;
    e = &g_9e8b10 + g_9e9730 * 1204;
    s = g_9e9730 != 0;
    m = g_sides[s].member[g_sides[s].b03].m01;
    *(&g_9e8b11 + s * 1204) = m;
    switch (a) {
    case 4:
        g_1dde8c8 = 0;
        if (*(unsigned short *)(e + 2) > 0) {
            do {
                unsigned short *q = (unsigned short *)(&g_9e8b10 + g_9e9730 * 1204) + g_1dde8c8;
                int x = q[2];
                if (x != 0) {
                    if ((unsigned short)x == q[3]) {
                        practice_deleteInputAtCursor();
                    } else {
                        g_1dde8c8++;
                    }
                } else {
                    g_1dde8c8++;
                }
            } while (g_1dde8c8 < *(unsigned short *)(e + 2));
        }
        g_1dde8c8 = 0;
        break;
    case 5:
        *(unsigned short *)(&g_9e8b12 + s * 1204) = 0;
        *(unsigned short *)(&g_9e8b14 + s * 1204) = 0;
        g_1dde8c8 = 0;
        break;
    case 6:
        g_1dde8c8 = 0;
        file_loadDataSync(s_404e70, (int)g_1d509c0);
        p = (char *)g_1d509c0;
        if (s)
            p += 0xE612;
        FUN_00127120(g_9cb290 + s * 0xE612 + m * 1202, p + m * 1202, 1202);
        file_loadDataSync(s_404e80, (int)g_1d509c0);
        goto L10;
    case 8:
    case 9:
        break;
    case 7:
        d = (unsigned short *)(g_9cb290 + s * 0xE612 + m * 1202);
        d[0] = *(unsigned short *)(&g_9e8b12 + s * 1204);
        FUN_00127120(d + 1, &g_9e8b10 + s * 1204 + 4, 1200);
        break;
    case 10:
    L10:
        g_9e95c0 = 9;
        practice_clearInputPlayFlags();
        f = &g_9e8b10 + s * 1204;
        d = (unsigned short *)(g_9cb290 + s * 0xE612 + m * 1202);
        FUN_00127120(f + 4, d + 1, 1200);
        *(unsigned short *)(&g_9e8b12 + s * 1204) = d[0];
        *f = 0;
        *(&g_9e8af0 + s * 12) = 0;
        *(unsigned short *)(&g_9e8af2 + s * 12) = 0;
        *(unsigned short **)(&g_9e8af4 + s * 12) = d;
        g_1dde8c8 = 0;
        g_1dde8b0 = 0;
        break;
    }
    g_9e9740 = 1;
}
