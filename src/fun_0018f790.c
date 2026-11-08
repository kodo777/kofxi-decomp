#include "symbols.h"

extern char s_364290[];
extern char s_3642a0[];
extern char s_3642b0[];
extern int g_9bcee0[4];
extern int g_9bcee4;
extern int g_9bcee8;
extern int g_9bceec;
extern int g_9bcef8;
extern int g_9bcf04;
extern int g_9bcf1c;
extern int g_9bcf10;
extern void FUN_003036d0(char *);
extern void FUN_003221b0(int, int, char *, char *, char *, int, int);

/* FUN_0018f790 0x18F790, 240 bytes */
int FUN_0018f790(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        g_9bcee0[i] = FUN_0032c8b0(5, i + 1);
    }
    g_9bcef8 = g_9bcee0[0];
    g_9bcf04 = g_9bcee4;
    g_9bcf10 = g_9bcee8;
    g_9bcf1c = g_9bceec;
    FUN_003036d0(s_364290);
    FUN_0018f460();
    FUN_003221b0(FUN_0032c8b0(5, 0), 0, s_364290, s_3642a0, s_3642b0, 2, 0);
    FUN_0018f460();
    return 1;
}
