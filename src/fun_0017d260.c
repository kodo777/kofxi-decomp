#include "symbols.h"

extern char g_3638a0[][4];
int FUN_00129e28(char *a, int b);

/* scene_NameEntryCheckBannedName 0x17D260, 128 bytes */
/* desc: Compares the entered name against a list of 20 strings and returns 0 on a match, 2 otherwise. */
int scene_NameEntryCheckBannedName(int arg)
{
    int ret = 2;
    unsigned char i = 0;
    do {
        if (FUN_00129e28(g_3638a0[i], arg) == 0) {
            ret = 0;
            break;
        }
        i++;
    } while (i < 20);
    return ret;
}
