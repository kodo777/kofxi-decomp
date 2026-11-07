#include "symbols.h"

extern unsigned char g_9bdc9d[];
extern unsigned char g_9bdcbd[];
extern unsigned char g_9bdccc[];
extern unsigned char g_9bdcdd[];
extern unsigned char g_9bdcec[];
extern unsigned char g_9bdee5[];
extern unsigned char g_9bdef4[];
extern unsigned char g_9bdf05[];
extern unsigned char g_9bdf14[];
extern unsigned char g_9bdf25[];
extern unsigned char g_9bdf34[];

extern void FUN_0014af50(void);
extern void FUN_0014b2f0(unsigned char a, int b, unsigned char c);

/* FUN_0014b240 0x14B240, 176 bytes */
void FUN_0014b240(void)
{
    FUN_0014af50();
    FUN_0014b2f0(*g_9bdc9d, 0, *g_9bdcac);
    FUN_0014b2f0(*g_9bdcbd, 1, *g_9bdccc);
    FUN_0014b2f0(*g_9bdcdd, 2, *g_9bdcec);
    FUN_0014b2f0(*g_9bdee5, 3, *g_9bdef4);
    FUN_0014b2f0(*g_9bdf05, 4, *g_9bdf14);
    FUN_0014b2f0(*g_9bdf25, 5, *g_9bdf34);
}
