#include "symbols.h"

extern char s_35d840[];
extern int g_4159c0[];
extern int g_415608;
extern void debug_nameStub(char *s);
extern void file_freeLoadSlots(void);

/* scene_CharaSelectRelease 0x131C70, 96 bytes */
/* desc: frees chara select resources and clears its tables; called from the chara select exit */
void scene_CharaSelectRelease(void)
{
    unsigned int i;
    int *p;

    debug_nameStub(s_35d840);
    file_freePackSlot(1);
    p = g_4159c0;
    i = 0;
    do {
        i++;
        *p = 0;
        p++;
    } while (i < 54);
    g_415608 = 0;
    file_freeLoadSlots();
}
