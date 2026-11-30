#include "symbols.h"

/* fx_releaseFlagsTask 0x1585D0, 80 bytes */
extern char *side_getMemberActor(int a);
extern void fx_deleteTask(void *p);

/* desc: task: once the actor has flag 0x10, clears bits 0x18 of its +0x59c and deletes itself */
void fx_releaseFlagsTask(int *obj)
{
    char *p = side_getMemberActor(*(int *)(obj[4] + 220));
    if (*(unsigned int *)(p + 624) & 0x10) {
        *(unsigned char *)(p + 1436) &= 0xe7;
        fx_deleteTask(obj);
    }
}
