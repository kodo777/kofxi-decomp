#include "symbols.h"

extern unsigned char g_1dcf360;
extern unsigned char g_9e9700[];
extern int g_9e9708[];
extern int g_9bd430[];
extern signed char FUN_00198080(unsigned char a, unsigned char b);
extern int FUN_001a4c80(int a);
extern void FUN_00198200(char *a0, int *out, int *a2);
extern int FUN_0032d2a0(unsigned int id);
extern int FUN_0032d390(void);
extern int FUN_0032d3d0(void);
extern void FUN_0032d010(char *a, int n);

#define ODD(src) \
        if (FUN_0032d390() == 0) { \
            g_1dcf360 = 0xFF; \
            break; \
        } \
        s0 = src; \
        if (s0 == 0xFF) { \
            g_1dcf360 = g_1dcf360 + 2; \
            break; \
        } \
        if (FUN_0032d2a0(s0)) { \
            g_1dcf360 = g_1dcf360 + 2; \
            break; \
        } \
        if (FUN_00198080(0, 0) == -1) { \
            FUN_0032d010(buf, s0); \
            i = FUN_0032d3d0(); \
            p = &g_9e9708[i]; \
            *p = FUN_001a4c80(0x183800); \
            g_9e9700[i] = s0; \
            FUN_00198200(buf, g_9bd430, p); \
            g_1dcf360 = g_1dcf360 + 1; \
        } \
        break;

#define EVEN \
        r = FUN_00198080(0, 0); \
        if (r == -2) break; \
        FUN_00197ff0(); \
        g_1dcf360 = g_1dcf360 + 1;

/* FUN_0032d410 0x32D410, 2160 bytes */
void FUN_0032d410(void)
{
    char buf[256];
    unsigned char s0;
    int i;
    int *p;
    signed char r;

    switch (g_1dcf360) {
    case 0:
        if (g_415d28 != 0) break;
        g_1dcf360 = g_1dcf360 + 1;
    case 1:
        ODD(g_sides[1].member[2].charaId)
    case 2:
        EVEN
    case 3:
        ODD(g_sides[1].member[1].charaId)
    case 4:
        EVEN
    case 5:
        ODD(g_sides[1].member[0].charaId)
    case 6:
        EVEN
    case 7:
        ODD(g_sides[0].member[2].charaId)
    case 8:
        EVEN
    case 9:
        ODD(g_sides[0].member[1].charaId)
    case 10:
        EVEN
    case 11:
        ODD(g_sides[0].member[0].charaId)
    case 12:
        r = FUN_00198080(0, 0);
        if (r == -2) break;
        FUN_00197ff0();
    case 13:
        g_1dcf360 = 0xFF;
        break;
    case 0xFF:
        break;
    }
}
