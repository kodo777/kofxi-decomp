/* NON-MATCHING best attempt: best 92.1%: regalloc swap (target self=s1, v(u16)=s0; ours self=s0, v=s1 when v is unsigned short; int v gets regs right but loses the u16 masks/idx andi a0). Tried int/u16/uint v, u8-returning 168d30, u16-returning 1684e0 */
#include "symbols.h"
#include "challenge.h"

extern int g_362cf4[];
extern int g_362d34[];
extern char s_362040[];
extern char s_361f50[];
extern int FUN_00171ab0(int);
extern int FUN_00168420(int);
extern unsigned char FUN_00168d30(int);
extern int FUN_001684e0(void *, void *, int, int);

/* FUN_00169590 0x169590, 336 bytes */
unsigned short FUN_00169590(char *self)
{
    unsigned short v = FUN_00168420(FUN_00171ab0(*(int *)(self + 0xdc)));
    unsigned char idx;
    if (g_gameMode == 7 && ((*(unsigned int *)(self + 0xdc) & 0xc) >> 2) == g_9e9720) {
        if ((*(volatile unsigned char *)&g_challenge.b0b) != 0) {
            v = 0;
        }
        if (((*(volatile unsigned int *)&g_challenge.flags) & 0x40000000) && (v & 1)) {
            v = v & 0xfffe;
        }
    }
    idx = FUN_00168d30(v);
    if (v & 1) {
        return FUN_001684e0(self, (void *)g_362cf4[idx], g_362d34[idx], 0);
    } else if (v & 2) {
        return FUN_001684e0(self, s_362040, 5, 0);
    } else {
        return FUN_001684e0(self, s_361f50, 10, 0);
    }
}
