#include "symbols.h"

extern void FUN_0019f720(int, void *, int);
extern char g_92ef40[];

/* FUN_001502A0 0x1502A0, 256 bytes */
/* desc: Passes the selected record table and its size to an empty function. */
void result_commitRecordStub(int arg)
{
    int i;
    unsigned short *p;

    switch (arg) {
    case 0:
        break;
    case 1:
        FUN_0019f720(1, g_92ef40, 12);
        break;
    case 2:
        p = &g_92ef30;
        for (i = 0; i < 5; i++) {
            if (*p >= 5) {
                pad_resetButtonConfig();
            }
            p++;
        }
        FUN_0019f720(2, &g_92ef30, 10);
        break;
    case 3:
        FUN_0019f720(3, g_92ee90, 160);
        break;
    case 4:
        FUN_0019f720(4, g_92ecd0, 120);
        break;
    }
}
