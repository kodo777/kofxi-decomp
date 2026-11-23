/* NON-MATCHING best attempt: best 99.6%: only the case 1/2 bodies differ: they use a0 where the target uses the switch value v1 (a0*5 should read the u8 switch temp). Fixes that worked: u8 a1 with a1 += 1 keeps daddiu a1,2 (74->77%); CW tests switch cases in reverse source order, so write case 6,7 and case 2,1,0 (->95.7%); int a0 holding the u8 return, a0=(uchar)(a0-1), switch((uchar)a0) drops the re-mask (->99.6%). Next: unsigned char v=(uchar)a0; switch(v) using v*5 in the cases */
#include "symbols.h"

extern unsigned char FUN_0014d580(int);

/* FUN_0014dab0 0x14DAB0, 208 bytes */
unsigned int FUN_0014dab0(unsigned int arg0, int *arg1)
{
    unsigned char a1;
    int a0 = FUN_0014d580(*arg1);
    a1 = 2;
    switch ((unsigned char)arg0) {
    case 6:
        break;
    case 7:
        a1 += 1;
        break;
    }
    if (a0 != 0) {
        a0 = (unsigned char)(a0 - 1);
    }
    switch ((unsigned char)a0) {
    case 2:
        a1 += (unsigned char)(a0 * 5 + 3);
        break;
    case 1:
        a1 += (unsigned char)(a0 * 5);
        break;
    case 0:
        break;
    }
    return (arg0 & ~0xFFF) | (a1 | 0x600);
}
