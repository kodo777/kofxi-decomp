#include "symbols.h"
extern int FUN_001b1328();
extern int FUN_001b12c0();
extern void FUN_001284a8(char *, ...);
extern void snd_startAfsRead(unsigned short, int);
extern int g_415d08;
extern int g_415d00;
extern int FUN_001b0348();
extern int FUN_001b1048();
extern void FUN_001b0a60();
extern void FUN_00101150();
extern void FUN_001b04a0();
extern void FUN_001b3fa8();
extern void FUN_001b40f0();
extern void FUN_001010b8();

/* snd_pollAfsRead 0x14AD20, 208 bytes */
/* desc: Polls the pending ADX file read, restarting it on a read error, and returns 1 after recording the result and closing the
 * handle. */
int snd_pollAfsRead(unsigned short a, int b)
{
    int r = FUN_001b1328(g_415d08);

    if (r != 3) {
        if (r == 4) {
            FUN_001b04a0(g_415d08);
            g_415d08 = 0;
            FUN_001284a8("\nADXF : ADXF_ReadNw Read Err!!\n");
            snd_startAfsRead(a, b);
            return 0;
        }
        FUN_001284a8(".");
        return 0;
    }
    g_415d00 = FUN_001b12c0(g_415d08);
    FUN_001b04a0(g_415d08);
    g_415d08 = 0;
    return 1;
}
/* file_loadAfsSync 0x14ADF0, 352 bytes */
/* desc: blocking ADXF read of an AFS file id with retry on "ADXF_ReadNw Read Err"; returns the sector-rounded size */
unsigned long file_loadAfsSync(unsigned short a, int b)
{
    int h;
    int s;
    int st;

    h = FUN_001b0348(0, a);
    s = FUN_001b1048(h) << 11;
    FUN_001b0a60(h, s / 2048, b);
    FUN_00101150(0, 0);
    st = FUN_001b1328(h);
    while (st != 3) {
        if (st == 4) {
            FUN_001b04a0(h);
            FUN_001284a8("\nADXF : ADXF_ReadNw Read Err!!\n");
            h = FUN_001b0348(0, a);
            s = FUN_001b1048(h) << 11;
            FUN_001b0a60(h, s / 2048, b);
            FUN_00101150(0, 0);
        }
        FUN_001b3fa8();
        FUN_001b40f0();
        FUN_001010b8(0);
        st = FUN_001b1328(h);
    }
    FUN_001b04a0(h);
    g_415d08 = 0;
    g_415d00 = 0;
    return (unsigned int)s;
}
