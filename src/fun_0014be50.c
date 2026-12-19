#include "symbols.h"
#include "port.h"
#include "scene.h"
extern int snd_pollStageBankStub(int);

/* snd_stepMatchBankLoad 0x14BE50, 624 bytes */
/* desc: Steps a state machine that loads the six team members' sound banks and the stage bank, returning 1 when done. */
int snd_stepMatchBankLoad(void)
{
    switch (g_415d28) {
    case 0:
        break;
    case 1:
        snd_resetMemberBanks();
        g_415d28++;
        break;
    case 2:
        if (snd_pollMemberBankLoad(g_sides[0].member[0].charaId, 0, 0)) {
            g_415d28++;
        }
        return 0;
    case 3:
        if (snd_pollMemberBankLoad(g_sides[0].member[1].charaId, 1, 1)) {
            g_415d28++;
        }
        return 0;
    case 4:
        if (snd_pollMemberBankLoad(g_sides[0].member[2].charaId, 2, 2)) {
            g_415d28++;
        }
        return 0;
    case 5:
        if (snd_pollMemberBankLoad(g_sides[1].member[0].charaId, 3, 3)) {
            g_415d28++;
        }
        return 0;
    case 6:
        if (snd_pollMemberBankLoad(g_sides[1].member[1].charaId, 4, 4)) {
            g_415d28++;
        }
        return 0;
    case 7:
        if (snd_pollMemberBankLoad(g_sides[1].member[2].charaId, 5, 5)) {
            g_415d28 = 0xff;
        }
        return 0;
    case 8:
    case 0xfe:
        if (snd_pollStageBankStub(g_stageId)) {
            g_415d28++;
        }
        return 0;
    case 0xff:
        g_415d28 = 0;
        return 1;
    }
    /* port: states 0, 1 and 9..0xFD return the caller's v0; the only caller, snd_updateFrame, discards the result */
    PORT_RETURN(0)
}
