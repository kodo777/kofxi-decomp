/* NON-MATCHING best attempt: best 93.1%: idx<n exit (target slt v1/bnez body/nop/b epilogue+4 = branch-over to a loop-weight label) tried 3 ways: (a) if(idx>=-1&&idx<n) for(;;){if(!F()||g>=0)return;...;return;} 90.6% - the branch-over pattern appears but on the g_3637d8 check instead (so it needs a loop header right after the idx<n test); (b) separate if(idx<-1)return; if(idx>=n)return; for(;;){...return;} 93.1% (loop without back edge is dropped); (c) while(idx<n){...;return;} 86.4% (bottom test kept, +12 bytes); (d) if(idx<n)goto body; return; body: 93.1% (folded). The loop part now matches; arg setup of FUN_001985d0 still loads g_9ba7d8 before g_9ba380[idx] (target: after, reusing v0). Untried: for(;idx<n;){...return;} with the test at the top, temp for g_9ba380[idx] before the call */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define result_onUnpackDone FUN_001774e0_shared_h
#define file_isUnpackDone FUN_00198390_shared_h
#include "symbols.h"
#include "port.h"
#undef result_onUnpackDone
#undef file_isUnpackDone

extern short g_3637d8;
extern char g_9bad80[];
extern unsigned char g_9bacf0[];
extern unsigned char g_9bac60[];
extern int g_9ba380[];
extern char g_9bad78[];
extern void *g_9ba7d8;
extern int file_isUnpackDone(void *p);
extern int FUN_001985d0(int a, void *b, void *c, void *d);
extern void result_onUnpackDone(void);

/* FUN_001775a0 0x1775A0, 432 bytes */
/* port: result_* callers declare it (int) */
void FUN_001775a0(PORT_REGW(long) arg)
{
    short idx = arg;
    int n = *(unsigned short *)(g_9baf68 + 4);
    int i;
    int *p;

    if (idx < -1) return;
    if (idx < n) goto body;
    return;
body:
    {
        if (file_isUnpackDone(g_9baf68) == 0) return;
        if (g_3637d8 >= 0) return;
        if (idx < 0) {
            i = 0;
            if (n > 0) {
                int *a = g_9ba380;
                char *b = g_9bad80;
                do {
                    if (*a != 0 && *b == 0) {
                        arg = (short)i;
                        break;
                    }
                    i++;
                    a++;
                    b++;
                } while (i < n);
            }
            idx = arg;
            if (idx < 0) return;
        }
        p = &g_9ba580[idx];
        if (*p == 0) {
            *p = FUN_001985d0(g_9ba380[idx], g_9ba7d8, g_9bad78, result_onUnpackDone);
            if (*p != 0) {
                g_9bacf0[idx] = 1;
                g_9bac60[idx] |= 0x10;
                g_3637d8 = arg;
            } else {
                g_9bacf0[idx] = 0;
                g_9bac60[idx] &= 0xef;
                g_3637d8 = -1;
            }
        }
        return;
    }
}
