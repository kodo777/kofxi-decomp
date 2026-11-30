#include "symbols.h"
extern void FUN_00102000(void *);
extern void FUN_00119130(void);
extern void FUN_001aef20(int, void *, int, void *);
extern int FUN_001af940(int);
extern void FUN_001b3658(void *, int);
extern void FUN_001b3670(int);
extern void FUN_001b7f40(int);
extern void FUN_001b85c8(int);
extern int FUN_001b87b8(int, void *, int);
extern void FUN_001b9d68(int, int, int);
extern void FUN_001ba088(int, int);
extern void FUN_001ba638(int, int);
extern void FUN_0081c2c0(void);
extern void FUN_00886cc0(void);
#include "slot.h"

extern int g_35e070;
extern unsigned char g_415d18;
extern int g_35e080[];
extern unsigned char g_415d88;
extern int g_415d90;
extern unsigned char g_415d98;
extern int g_8fe4c0;
extern int g_87eae0;
extern char s_3dcef0[];
extern char g_92e700[];
extern char g_8fe500[];
extern char g_87eb00[];
extern void snd_vsyncCallback(void);
extern void file_loadAfsSync(int, void *);
extern void FUN_00119288();
extern void FUN_001b3fa8(void);
extern void FUN_001b40f0(void);
extern void FUN_001010b8(int);

/* snd_init 0x14C2E0, 1024 bytes */
/* desc: one-time sound setup: SPU commands, opens kofxibgm.afs, creates players and slots, loads base banks */
void snd_init(void)
{
    int cfg[5];
    unsigned short i;

    if (g_35e070 != 0x19720515) {
        FUN_001b85c8(0);
        FUN_001b3670(0);
        FUN_00102000(snd_vsyncCallback);
        FUN_00119130();
        FUN_001b3658(snd_adxErrorCallback, 0);
        FUN_00119288(1, 0x8010, 0x980, 0);
        FUN_00119288(1, 0x8010, 0xA80, 0);
        FUN_00119288(1, 0x8010, 0x981, 0);
        FUN_00119288(1, 0x8010, 0xA81, 0);
        cfg[1] = 7;
        cfg[3] = 10;
        ((short *)cfg)[4] = 0;
        cfg[4] = 300;
        ((short *)cfg)[5] = 0;
        FUN_00119288(1, 0x8070, 3, 1);
        FUN_00119288(1, 0x8130, 1, cfg);
        FUN_00119288(1, 0x8150, 1, 1, 7);
        FUN_00119288(1, 0x80f0, 1, 1);
        for (i = 0; i < 30; i++) {
            FUN_001b3fa8();
            FUN_001b40f0();
            FUN_001010b8(0);
        }
        FUN_00119288(1, 0x8010, 0xB81, 0x3FFF);
        FUN_00119288(1, 0x8010, 0xC81, 0x3FFF);
        FUN_00119288(1, 0x8030, 0x1901, 0xFFFFFF);
        FUN_00119288(1, 0x8030, 0x1B01, 0xFFFFFF);
        FUN_00119288(1, 0x8010, 0x800, 0xCCC);
        FUN_00119288(1, 0x8010, 0x801, 0xCFC);
        FUN_001aef20(0, s_3dcef0, 0, g_92e700);
        for (;;) {
            if (FUN_001af940(0) == 3) break;
            FUN_001b3fa8();
        }
        g_415d88 = g_9cb26a & 7;
        g_415d90 = g_35e080[g_415d88];
        FUN_001b7f40(-1);
        g_8fe4c0 = FUN_001b87b8(2, g_8fe500, 0x301e4);
        FUN_001b9d68(g_8fe4c0, 0, -128);
        FUN_001b9d68(g_8fe4c0, 1, -128);
        FUN_001ba638(g_8fe4c0, 75);
        FUN_001ba088(g_8fe4c0, g_415d90);
        g_87eae0 = FUN_001b87b8(2, g_87eb00, 0x81c0);
        FUN_001b9d68(g_87eae0, 0, -128);
        FUN_001b9d68(g_87eae0, 1, -128);
        for (i = 0; i < 14; i++) {
            Slot *s = &g_slots[i];
            s->f4 = FUN_001b87b8(1, (char *)s + 0x40, 0x4100);
            s->f0 = 0;
        }
        file_loadAfsSync(3, FUN_00886cc0);
        file_loadAfsSync(7, FUN_0081c2c0);
        g_415d98 = 0xFF;
        snd_applySoundOptions();
        FUN_00119288(1, 0x8010, 0x980, 0x3FFF);
        FUN_00119288(1, 0x8010, 0xA80, 0x3FFF);
        FUN_00119288(1, 0x8010, 0x981, 0x3FFF);
        FUN_00119288(1, 0x8010, 0xA81, 0x3FFF);
        g_35e070 = 0x19720515;
        g_415d18 = 0;
    }
}
