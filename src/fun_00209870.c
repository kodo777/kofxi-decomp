#include "symbols.h"

/* FUN_00209870 0x209870, 224 bytes */
void FUN_00209870(char *a, char *b)
{
    unsigned char *p = g_1c09c20;

    while (*p != 10) p++;
    p++;
    while (*p != 10) p++;
    p++;
    while (*p != 10) {
        *a++ = *p++;
    }
    *a = 0;
    p++;
    while (*p != 10) {
        *b++ = *p++;
    }
    *b = 0;
}
