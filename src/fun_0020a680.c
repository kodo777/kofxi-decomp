#include "symbols.h"

int FUN_0020a680(unsigned char arg0) {
    int i = 0;
    unsigned char *p = g_1c0a450;
    unsigned char c = *p;

    if (c != 0) {
        do {
            if (c == arg0) {
                return i;
            }
            c = *++p;
            i++;
        } while (c != 0);
    }
    if (i >= 4) {
        i = 0;
    }
    g_1c0a450[i] = arg0;
    return i;
}
