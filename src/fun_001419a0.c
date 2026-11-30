#include "symbols.h"

extern void actor_updateTurnFlag(char *);
extern void FUN_0016b220(char *);

/* bullet_commandControlTask 0x1419A0, 208 bytes */
/* desc: Per-frame control task of script-created bullets that advances their command and deletes them when finished. */
void bullet_commandControlTask(char *arg0)
{
    char *p = *(char **)(arg0 + 0x10);
    short r;
    unsigned short u;

    *(unsigned int *)(p + 0x494) &= 0xFDFFFFFF;
    *(unsigned int *)(p + 0x498) &= ~0x20;
    *(unsigned int *)(p + 0x498) &= ~0x80;
    actor_updateTurnFlag(p);
    bullet_handleContact(p);
    if (*(unsigned short *)(p + 0x5E0) & 0x8000) {
        bullet_deleteControlTask(arg0);
        return;
    }
    r = actor_checkFlagBranches(p);
    if (r != -1) {
        *(unsigned short *)(p + 0xF0) = r;
        FUN_0016b220(p);
    }
    u = *(unsigned short *)(p + 0xF2);
    if (u != 0xffff) {
        *(unsigned short *)(p + 0xF0) = u;
        FUN_0016b220(p);
    }
}
