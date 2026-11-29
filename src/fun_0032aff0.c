#include "symbols.h"
#include "camera.h"
#include "stage.h"

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpIfOffscreen 0x32AFF0, 304 bytes */
/* desc: Script opcode that switches script when an object that has been inside the stage or camera view is now outside it. */
int obj_scriptOpJumpIfOffscreen(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    int n = 0;
    if (a[1] != 0) {
        if (((unsigned char *)b)[628] & 8) {
            short y = *(short *)(b + 2);
            short x;
            if (y < 0) n++;
            if (g_stage.h < y) n++;
            x = *(short *)b;
            if (x < 0) n++;
            if (g_stage.w < x) n++;
            if (n != 0) obj_scriptRequest(b, v);
        }
    } else if (((unsigned char *)b)[628] & 16) {
        short y = *(short *)(b + 2);
        short x;
        if (y < g_cam.viewTop) n++;
        if (g_cam.viewBottom < y) n++;
        x = *(short *)b;
        if (x < g_cam.viewLeft) n++;
        if (g_cam.viewRight < x) n++;
        if (n != 0) obj_scriptRequest(b, v);
    }
    return 2;
}
