#include "symbols.h"

extern char s_3d0c60[];
extern void FUN_0019f300(char *s);

/* file_freePackSlot3 0x3208A0, 48 bytes */
/* desc: Frees file pack slot 3 and then passes a fixed string to a follow-up call. */
void file_freePackSlot3(void)
{
    file_freePackSlot(3);
    FUN_0019f300(s_3d0c60);
}
