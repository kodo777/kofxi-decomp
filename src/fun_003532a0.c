#include "symbols.h"
extern void challenge_resultBannerTask(void);
#include "challenge.h"
#include "settings.h"

typedef struct TaskP { char b0; char b1; char pad[0x12]; int w14; } TaskP;

extern unsigned char (*g_3d9870[])(void);
extern unsigned char (*g_1dfbf20)(void);
extern void challenge_setActorClearFlags(int);
extern char s_405580[];

/* challenge_updateFight 0x3532A0, 464 bytes */
/* desc: per-frame challenge mode fight update that runs the current challenge's check and handles clearing it */
void challenge_updateFight(void)
{
    unsigned char r;
    if (g_gameMode == 7 && g_9bd9d0 != 0xFF && (g_1d4d918 & 4)) {
        switch (g_challenge.b01) {
        case 0:
            g_settings.arcadeMode = 1;
            g_settings.opt3 = 0;
            g_challenge.b34 = g_sides[0].b28;
            g_challenge.b37 = g_sides[1].b28;
            g_challenge.b35 = g_sides[0].b29;
            g_challenge.b38 = g_sides[1].b29;
            g_challenge.b36 = g_sides[0].b2a;
            g_challenge.b39 = g_sides[1].b2a;
            g_challenge.b01 = g_challenge.b01 + 1;
            return;
        case 1:
            g_settings.arcadeMode = 1;
            g_1dfbf20 = g_3d9870[g_challenge.b00];
            r = g_1dfbf20();
            g_challenge.b0b = r;
            if (r) {
                void *q = task_create(challenge_resultBannerTask, s_405580, 0, 0x34, 0)->work;
                ((TaskP *)q)->b1 = 0;
                ((TaskP *)q)->w14 = 0;
                g_1dfbf28 = 2.0f;
                g_1dde7e0 = 0;
                g_1dde7e8 = 0;
                if (g_challenge.b0b == 1)
                    g_9bec50[g_challenge.b00] = 1;
                g_challenge.b01 = g_challenge.b01 + 1;
                return;
            }
            break;
        case 2:
            challenge_setActorClearFlags(2);
            break;
        }
    }
}
