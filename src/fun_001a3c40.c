#include "symbols.h"

extern void FUN_0010cca0(int);
extern void FUN_002eccb0(void);
extern void FUN_0021eda0(void);
extern void FUN_001284a8(char *);
extern int FUN_00114a18(char *, int, int, int, int, int);
extern void FUN_0010fec8(void);
extern int FUN_0011c860(int *);

/* FUN_001a3c40 0x1A3C40, 208 bytes */
void FUN_001a3c40(int a)
{
    int sp;

    for (;;) {
        FUN_0010cca0(a);
        if (g_9e9478 & 0xFF000000) {
            FUN_002eccb0();
        }
        FUN_0021eda0();
        FUN_001284a8(s_3df5f0);
        do {
        } while (FUN_00114a18(s_3df610, 0x4402, 0, 0, 0, 0) < 0);
        FUN_0010fec8();
        do {
            while (!FUN_0011c860(&sp)) {
            }
        } while (sp != 0);
    }
}

extern void FUN_0010cc90(void);

/* FUN_001a3d00 0x1A3D00 */
void FUN_001a3d00(void)
{
    FUN_0010cc90();
}
