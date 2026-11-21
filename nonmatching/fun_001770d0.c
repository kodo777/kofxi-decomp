/* NON-MATCHING best attempt: best 96.9%: (was 91.9%) fixed: no ushort local, 'if (g_9ba7c0 >= cnt) g_9ba7c0 = 0; for (i = g_9ba7c0;...)' gives store-forwarded andi a0,zero,0xffff; cnt load before arg load fixes g_9baf68/g_9ba7d8 order (only lui a0/v1 swap left). Inner loop 'if (FUN_00178040(arg) != 0) {store; return;} FUN_0019f390(j);' gets layout right but beqzl instead of sltu/xori/bnezl; 'int busy = FUN()!=0; if (busy)' gives sltu+extra sltu+xori (95.2%); 'if (!busy) call else store' gives sltu+bnez. Remaining: register assignment (target s3=s3var s5=i s2=flags s1=entry s4=j; ours s5,s4,s1,s3,s2) and the sltu/xori form */
#include "symbols.h"

extern unsigned short g_9ba7c0;
extern unsigned short g_9ba7b8;
extern unsigned short g_363800;
extern unsigned char g_9bac60[];
extern unsigned char g_9babe0[];
extern unsigned char g_9baf70[];
extern int g_9ba380[];
extern int g_9ba7d8;
extern void FUN_0019f340(void *p);
extern void FUN_0019f390(int i);
extern int FUN_00178040(int a);
extern void FUN_001769b0(void *p);

/* FUN_001770d0 0x1770D0, 640 bytes */
void FUN_001770d0(void)
{
    int s3;
    int arg;
    int cnt;
    int i;
    cnt = *(unsigned short *)((char *)g_9baf68 + 4);
    arg = g_9ba7d8;
    s3 = 0;
    if (g_9ba7c0 >= cnt) {
        g_9ba7c0 = 0;
    }
    for (i = g_9ba7c0; i < cnt; i++) {
        unsigned char *f = &g_9bac60[i];
        unsigned *e = (unsigned *)(g_9baf70 + i * 12);
        if ((*f & 0x40) && (*f & 0xa) && (*f & 0x80)) {
            if (!(*f & 8)) {
                if (*f & 2) {
                    *f |= 8;
                }
                continue;
            }
            if (e[0] != 0) {
                int j, n;
                FUN_0019f340(e);
                if (i == g_363800) {
                    s3 = g_9ba7b8;
                }
                n = e[1];
                for (j = s3; j < n; j++) {
                    if (FUN_00178040(arg) != 0) {
                        g_9ba7b8 = j;
                        return;
                    }
                    FUN_0019f390(j);
                }
            }
            g_363800 = -1;
            g_9ba7b8 = 0;
            FUN_001769b0(e);
            e[1] = 0;
            g_9babe0[i] = 1;
            e[2] = 0;
            if (*f & 2) {
                FUN_001769b0(&g_9ba580[i]);
                FUN_001769b0(&g_9ba380[i]);
                *f &= 0xd3;
            }
            *f &= 0xbc;
            *f &= 0x7f;
            if (FUN_00178040(arg) != 0) {
                return;
            }
        }
    }
    g_9ba7c0 = 0;
}
