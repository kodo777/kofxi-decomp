#include "symbols.h"

extern void result_writeRecordNull(int, void *, int);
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
        result_writeRecordNull(1, g_92ef40, 12);
        break;
    case 2:
        p = &g_92ef30;
        for (i = 0; i < 5; i++) {
            if (*p >= 5) {
                pad_resetButtonConfig();
            }
            p++;
        }
        result_writeRecordNull(2, &g_92ef30, 10);
        break;
    case 3:
        result_writeRecordNull(3, g_92ee90, 160);
        break;
    case 4:
        result_writeRecordNull(4, g_92ecd0, 120);
        break;
    }
}
