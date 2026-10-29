/* NON-MATCHING best attempt: 90.8%: unchanged after retry. Retry tried: 6-byte struct table {a,b,c} at 0x35E230 (86.9%, loses the u16 andi 0xffff of id*3), decl order swap, u8 param + u16 index, temp for the g_415ce8 value; all leave idx in a1/table in a0 (target a2/a1, g_415ce8 lui later). */
#include "symbols.h"

extern int g_8fe4c0;
extern unsigned char g_415ce8;
extern unsigned char g_9cb269;
extern unsigned short g_35e230[];
extern unsigned short g_35e232[];
extern unsigned short g_35e234[];
void FUN_0014c0c0(void);
void FUN_001bb010(int a, int b);
void FUN_001b4a30(int a, int b);
void FUN_001bbe20(int a, int b, int c);

/* FUN_0014cb80 0x14CB80, 224 bytes */
void FUN_0014cb80(int id)
{
    unsigned short v;
    unsigned int i;

    if (g_415ce8 == 0) {
        i = (unsigned short)((id & 0xff) * 3);
        g_415ce8 = g_35e234[i];
        if (g_9cb269 != 0) {
            v = g_35e230[i];
        } else {
            v = g_35e232[i];
        }
        FUN_0014c0c0();
        FUN_001bb010(g_8fe4c0, 1);
        FUN_001b4a30(g_8fe4c0, 0);
        FUN_001bbe20(g_8fe4c0, 0, v);
        FUN_001bb010(g_8fe4c0, 0);
    }
}
