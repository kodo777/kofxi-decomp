#include "symbols.h"

extern int g_9b4828, g_9b4838, g_9b483c, g_9b4848, g_3635b0;
extern int D_9BBB74;
extern char s_3635b8[], s_3635c0[], s_363428[], s_363430[];
extern int FUN_0018e750(void *a);
extern int FUN_001983b0(int a);
extern void FUN_0018f420(int *p);
extern int FUN_0018f4b0(char *p, int n);
extern void FUN_00197ff0(void);
extern void FUN_00322030();
extern int FUN_003036a0(void);
extern void FUN_003036d0(char *s);
extern void FUN_003221b0(int a, int b, char *c, char *d, char *e, int f, int g);
extern void FUN_00171380(int p);

/* FUN_001711b0 0x1711B0, 464 bytes */
void FUN_001711b0(int p)
{
    int tmp;
    int i;
    int *q;

    switch (g_9b4828) {
    case 0:
        g_9b4838 = 0;
        g_9b483c = 0;
        FUN_00322030(0x30);
        g_9b4828 = 0x10;
    case 0x10:
        tmp = FUN_0018e750((void *)g_3635b0);
        g_9b4838 = FUN_001983b0(tmp);
        FUN_0018f420(&tmp);
    case 0x20:
        g_9b4848 = g_9b4838;
        g_9b4828 = 0x21;
    case 0x21:
        FUN_003036d0(s_3635c0);
        FUN_00197ff0();
        g_9b4828 = 0x22;
        g_9bbb70[0] = 0;
        D_9BBB74 = 0;
        return;
    case 0x22:
        if (FUN_003036a0() != 0) {
            g_9b4828 = 0x30;
            FUN_00197ff0();
            FUN_0018f460();
            FUN_00322030();
        }
        return;
    case 0x30:
        if (FUN_0018f4b0(s_3635b8, 1) != 0) {
            q = g_9bbb70;
            i = 0;
            do {
                FUN_003221b0(*q, 0, s_3635c0, s_363428, s_363430, 0, 0);
                q++;
            } while (++i == 0);
            FUN_0018f460();
            g_9b4828 = 0;
            scene_change(FUN_00171380, p);
        }
        return;
    }
}
