#include "symbols.h"

extern void FUN_00350dc0(void);
extern int FUN_002ed2f0(unsigned char *, int, int *, unsigned char *);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00351a40(void);

/* FUN_003519c0 0x3519C0, 128 bytes */
void FUN_003519c0(void)
{
    unsigned char sp1F;
    unsigned char buf[4];
    int sp14;

    FUN_00350dc0();
    if (FUN_002ed2f0(buf, 4, &sp14, &sp1F) != 0 && sp1F != g_9e9490) {
        g_9e9498 = buf[0];
        if (buf[0] < 99) {
            g_9e9498 = (buf[0] & 0xFF) + 1;
        }
        FUN_002099d0(FUN_00351a40);
    }
}
