#include "symbols.h"

extern unsigned char g_9b4820;
extern struct { unsigned short v; char pad[0x246]; } g_9bdb62[]; /* stride 0x248 */
extern void FUN_0017dac0(void *p);

/* FUN_0017df10 0x17DF10, 96 bytes */
void FUN_0017df10(void *arg0)
{
    if (g_9b4820 & 1) {
        unsigned char i = **(unsigned char **)((char *)arg0 + 0x10);
        g_9bdb62[i].v |= 1;
        FUN_0017dac0(arg0);
    }
}
