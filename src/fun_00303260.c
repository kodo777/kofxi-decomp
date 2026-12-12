#include "symbols.h"

typedef struct { unsigned char pad[0x3d]; unsigned char flags; unsigned char pad2[6]; } Slot44;
extern Slot44 g_1cb0d00[];
extern unsigned int g_1cb0c68;
extern unsigned int g_1cb0c60;
extern void gfx_sortUiQuadsByDepth();
extern void gfx_sendTextureSlots();
extern void gfx_uploadUiEntryTexture();
extern void gfx_buildUiQuadPacket();

/* gfx_renderUiQuads 0x303260, 480 bytes */
/* desc: Sorts the queued UI quads, builds their packets with the needed texture uploads and sends them in batches. */
void gfx_renderUiQuads(void)
{
    unsigned int i;
    Slot44 *p;

    gfx_sortUiQuadsByDepth(g_1cb0d00, g_1cb0c68);
    g_1cb0c60 = 0;
    gfx_resetUiPacketPtr();
    i = 0;
    if (g_1cb0c68 != 0) {
        p = g_1cb0d00;
        do {
            unsigned char f = p->flags;
            if (f & 0x10) {
                if (g_1cb0c60 != 0) {
                    gfx_sendTextureSlots();
                    gfx_resetUiPacketPtr();
                    g_1cb0c60 = 0;
                }
                gfx_buildUiQuadPacket(p);
                gfx_uploadUiSharedTexture();
                gfx_resetUiPacketPtr();
            } else if (f & 0x20) {
                if (g_1cb0c60 != 0) {
                    gfx_sendTextureSlots();
                    gfx_resetUiPacketPtr();
                    g_1cb0c60 = 0;
                }
                gfx_buildUiQuadPacket(p);
                gfx_uploadUiEntryTexture(p);
                gfx_resetUiPacketPtr();
            } else if (f & 0x40) {
                if (g_1cb0c60 != 0) {
                    gfx_sendTextureSlots();
                    gfx_resetUiPacketPtr();
                    g_1cb0c60 = 0;
                }
                gfx_buildUiQuadPacket(p);
                gfx_uploadUiSlotTexture(p->flags & 0xf);
                gfx_resetUiPacketPtr();
            } else {
                gfx_buildUiQuadPacket(p);
                g_1cb0c60 = g_1cb0c60 + 1;
                if (g_1cb0c60 >= 0xb8) {
                    gfx_sendTextureSlots();
                    gfx_resetUiPacketPtr();
                    g_1cb0c60 = 0;
                }
            }
            i++;
            p++;
        } while (i < g_1cb0c68);
    }
    if (g_1cb0c60 != 0) {
        gfx_sendTextureSlots();
    }
}
