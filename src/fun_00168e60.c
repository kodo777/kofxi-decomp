#include "symbols.h"
#include "actor.h"

extern void FUN_00168f40(char *a);
extern void FUN_001690a0(char *a);
extern void FUN_00169210(char *a);
extern void FUN_001692f0(char *a);
extern void FUN_00169440(char *a);
extern void FUN_00169590(char *a);
extern void FUN_001696e0(char *a);
extern void FUN_00169850(char *a);

/* FUN_00168e60 0x168E60, 224 bytes */
void FUN_00168e60(char *a)
{
    int f;
    if (((Actor *)a)->flags490 & 0x2000) {
        FUN_00168f40(a);
    } else {
        f = ((Actor *)a)->state;
        if (f & 0x20) {
            FUN_001690a0(a);
        } else if (f & 0x1000) {
            FUN_00169210(a);
        } else if (f & 0x10) {
            FUN_001692f0(a);
        } else if (f & 8) {
            FUN_00169440(a);
        } else if (f & 4) {
            FUN_00169590(a);
        } else if (f & 0x380000) {
            FUN_001696e0(a);
        } else {
            FUN_00169850(a);
        }
    }
}
