#include "symbols.h"

extern void FUN_0010f948(char *s);
extern void FUN_003436e0(void (*fn)(void));
extern char s_405320[];
extern void FUN_00350850(void);
extern void FUN_003507e0(void);

/* FUN_003507a0 0x3507A0 */
void FUN_003507a0(void)
{
    FUN_00347260(FUN_00350850);
}

/* FUN_003507b0 0x3507B0 */
void FUN_003507b0(void)
{
    FUN_0010f948(s_405320);
    FUN_003436e0(FUN_003507e0);
}
