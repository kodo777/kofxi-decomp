#include "symbols.h"
#include "port.h"

/* one of the actor's two command records at 0x3B0 (0x1C bytes each) */
typedef struct {
    char pad0[0xA];
    unsigned short animId;      /* 0x0A the animation the command belongs to */
    char pad1[0x16 - 0xC];
    unsigned short command;     /* 0x16 fed to the pad slot */
    char pad2[0x1C - 0x18];
} CmdRec16a6b0;

/* the actor as this function reads it: Actor's members up to 0x3B0, then the command records */
typedef struct {
    char pad0[0xDC];
    unsigned int id;            /* 0x0DC = Actor.id */
    char pad1[0xEC - 0xE0];
    unsigned short animId;      /* 0x0EC = Actor.animId */
    char pad2[0x3B0 - 0xEE];
    CmdRec16a6b0 cmd[2];        /* 0x3B0 */
} Cmd16a6b0;

extern Cmd16a6b0 *side_getPointActor(unsigned int side);
extern int pad_feedSlotCommand(int port, int ch, unsigned short command, unsigned short level);

/* FUN_0016a6b0 0x16A6B0, 160 bytes */
/* desc: Feeds the point actor's command for its current animation to the actor's pad slot (channel 4). */
int FUN_0016a6b0(Actor *a)
{
    int port;
    Cmd16a6b0 *p;
    int i;

    p = side_getPointActor(a->id);
    if (!p) {
        return 0;
    }
    port = actor_getPadSlot(a->id);
    for (i = 0; i < 2; i++) {
        if (p->cmd[i].animId != p->animId) {
            continue;
        }
        PORT_ONLY(port =) pad_feedSlotCommand(port, 4, p->cmd[i].command, 1);
        break;
    }
    /* port: the original falls off the end with v0 = pad_feedSlotCommand's result after a match, else actor_getPadSlot's
     * (its only caller, 0x13C6F0, ignores it) */
    PORT_RETURN(port)
}
