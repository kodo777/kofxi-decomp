#include "symbols.h"

int FUN_003369a0(unsigned short arg0, signed char arg1) {
    if ((arg1 & 1) && (g_9bea22 & arg0)) {
        return 1;
    }
    if ((arg1 & 2) && (g_9bea2e & arg0)) {
        return 1;
    }
    return 0;
}
