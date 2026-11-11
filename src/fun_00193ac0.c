#include "symbols.h"

extern signed char g_9bcf28;
extern int g_9bcf30;
extern int g_9bcf40;
extern int g_365ba8;
extern float g_365bb8;
extern char s_365bb0[];
extern char s_364e38[];
extern char s_364e40[];
extern int g_9bbb70[];
extern void FUN_00322030(float *p);
extern int FUN_0018e750(int a);
extern int FUN_001983b0(int a);
extern void FUN_0018f420(int *p);
extern void FUN_003036d0(char *s);
extern void FUN_00197ff0(void);
extern int FUN_003036a0(float *p);
extern int FUN_0018f4b0(float *p, int a);
extern void FUN_003221b0(int a, int b, char *c, char *d, char *e, int f, int g);
extern void FUN_00193c50(int);

/* FUN_00193ac0 0x193AC0, 400 bytes */
void FUN_00193ac0(int arg)
{
    int t;
    float f = g_365bb8;

    float *p = &f;
    int s = g_9bcf28;

    switch (s) {
    case 0:
        g_9bcf30 = 0;
        FUN_00322030(p);
        g_9bcf28 = 0x10;
    case 0x10:
        t = FUN_0018e750(g_365ba8);
        g_9bcf30 = FUN_001983b0(t);
        FUN_0018f420(&t);
        g_9bcf28 = 0x20;
        break;
    case 0x20:
        g_9bcf40 = g_9bcf30;
        g_9bcf28 = 0x21;
    case 0x21:
        FUN_003036d0(s_365bb0);
        FUN_00197ff0();
        g_9bcf28 = 0x22;
        FUN_0018f460();
        break;
    case 0x22:
        if (FUN_003036a0(p))
            g_9bcf28 = 0x30;
        break;
    case 0x30:
        if (FUN_0018f4b0(p, 1)) {
            FUN_003221b0(g_9bbb70[0], 0, s_365bb0, s_364e38, s_364e40, 0, 0);
            g_9bcf28 = 0;
            FUN_0018f460();
            scene_change((SceneFn)FUN_00193c50, arg);
        }
        break;
    }
}
