#include "symbols.h"

typedef struct Obj17d {
    char pad0[0x270];
    unsigned f270;
    char pad1[0x494 - 0x274];
    unsigned f494;
    char pad2[0x5f8 - 0x498];
    char sub[1];
} Obj17d;
extern void actor_clearShake(char *p);

extern unsigned short pad_getSlotInput(int a, int b);
extern unsigned short g_9bb6b0[];
extern short g_9bb6b8[];
extern short g_9bb6c0[];
extern unsigned char g_9bb6a8[];
extern unsigned short g_repeatDelayTbl[];

/* scene_NameEntryUpdateRepeatKeys 0x17D2E0 */
/* desc: identical body to actor_enterMemberState1; entry hook for member state 12. */
void actor_enterMemberState12(Obj17d *o) { o->f494 &= ~0x8000000; o->f270 &= ~0x600; actor_clearShake(o->sub); }
