/* libsdr (sound data remote: SPU2 commands run on the IOP). M0 has no audio: every command is accepted and returns 0
   (the game reads no result; sceSdRemote's real return is the IOP function's, e.g. sceSdGetParam values: none are read). */
#include "ps2rt.h"

int FUN_00119130(void) { return 0; }                          /* sceSdRemoteInit */
int FUN_00119288(int arg, int cmd, ...) { (void)arg; (void)cmd; return 0; }   /* sceSdRemote(1, command, ...) */
