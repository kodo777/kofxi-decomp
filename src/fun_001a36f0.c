#include "symbols.h"

extern void FUN_0010f948(char *s);
extern void FUN_001103a8(int);
extern void FUN_0011bc88(int);
extern int  FUN_00116518(char *);
extern int  FUN_001164c8(void);
extern void FUN_00115778(void);
extern void FUN_00111f08(void);
extern void FUN_0011c918(int);
extern void FUN_00115098(void);
extern void FUN_0011c188(int);
extern int  FUN_00115fe8(void *, int, char *);
extern void FUN_001a3d10(void);
extern int  FUN_001a7f60(void);
extern char s_3df440[], s_3df460[], D_3DF480[], D_3DF4E0[], s_3df500[], s_3df518[];
extern int g_9e97b0;

typedef struct Slot {
    char flag;
    char pad[0x4F];
    int state;
} Slot;
extern Slot g_366440[];

/* FUN_001a36f0 0x1A36F0, 688 bytes */
void FUN_001a36f0(void)
{
    Slot *e;
    Slot *p;

    FUN_0010f948(s_3df440);
    FUN_001103a8(0);
    FUN_0011bc88(0);
    while (!FUN_00116518(s_3df460)) {
    }
    while (!FUN_001164c8()) {
    }
    FUN_001103a8(0);
    FUN_00115778();
    FUN_00111f08();
    FUN_0011bc88(0);
    FUN_0011c918(2);
    FUN_00115098();
    FUN_0011c188(0);
    if (g_366440[0].flag) {
        e = g_366440;
        p = g_366440;
        do {
            int st = e->state;
            if (st == 1) {
                if (FUN_00115fe8(p, 0, 0) > 0) {
                    FUN_001a3d10();
                }
            } else if (st == 2) {
                while (FUN_00115fe8(p, 0x5A, D_3DF480) < 0) {
                }
            } else if (st == 3) {
                while (FUN_00115fe8(p, 0x16, D_3DF4E0) < 0) {
                }
            } else if (st == 4) {
                if (FUN_00115fe8(p, 0, 0) > 0) {
                    g_9e97b0 = 1;
                }
            } else if (st == 5) {
                while (FUN_00115fe8(p, 0x14, s_3df500) < 0) {
                }
            } else if (st == 6) {
                if (g_9e97b0) {
                    while (FUN_00115fe8(p, 0, 0) < 0) {
                    }
                } else {
                    FUN_00115fe8(p, 0, 0);
                }
            } else {
                while (FUN_00115fe8(p, 0, 0) < 0) {
                }
            }
            e++;
            p = (Slot *)((char *)p + 0x54);
        } while (e->flag);
    }
    while (FUN_001a7f60() < 0) {
    }
    FUN_0010f948(s_3df518);
}
