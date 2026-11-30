#include "symbols.h"
extern void FUN_001103a8(int);
extern void FUN_00111f08(void);
extern void FUN_00115098(void);
extern void FUN_00115778(void);
extern int FUN_001159b8(int, int, int, void *);
extern int FUN_00115bc0(int);
extern int FUN_00115c50(void *);
extern int  FUN_00115fe8(void *, int, char *);
extern int  FUN_001164c8(void);
extern int  FUN_00116518(char *);
extern void FUN_0011bc88(int);
extern void FUN_0011c918(int);
extern int  FUN_001a7f60(void);
extern void FUN_0011c188(int);
extern char s_3df440[];
extern char s_3df460[];
extern char D_3DF480[];
extern char D_3DF4E0[];
extern char s_3df500[];
extern char s_3df518[];
extern int g_9e97b0;
typedef struct Slot {
    char flag;
    char pad[0x4F];
    int state;
} Slot;
extern Slot g_366440[];
extern void FUN_0010f948(void *, ...);
extern char D_3DF520[];
extern char D_3DF540[];
extern char D_3DF560[];
extern char D_3DF580[];
extern char D_3DF5A0[];
extern char D_3DF5B0[];
extern char D_3DF5D0[];
typedef struct { char n[0x54]; } R54;
extern R54 D_3669E0[];
extern char D_366BE0[];
void sys_swapIopModules(void);

/* sys_initIop 0x1A36F0, 688 bytes */
/* desc: Prints "IOP Initializing...", reboots the IOP and loads the module list. */
void sys_initIop(void)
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
                    sys_createPowerOffThread();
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
/* sys_swapIopModules 0x1A39A0, 672 bytes */
/* desc: Stops and unloads one list of IOP modules and then loads another list. */
void sys_swapIopModules(void)
{
    int sp[1];
    int i;
    int h;
    int off;
    char *p;
    char *q;

    FUN_0010f948(D_3DF520);
    i = 0;
    if (D_366BE0[0] != 0) {
        do {
            off = i * 0x54;
            h = FUN_00115c50(D_3669E0[i].n);
            if (h < 0) {
                FUN_0010f948(D_3DF540, (char *)D_3669E0 + off);
                i++;
            } else if (FUN_001159b8(h, 0, 0, &sp[0]) < 0 && h < 0) {
                FUN_0010f948(D_3DF560, (char *)D_3669E0 + off);
                i++;
            } else if (FUN_00115bc0(h) < 0 && h < 0) {
                FUN_0010f948(D_3DF580, (char *)D_3669E0 + off);
                i++;
            } else {
                FUN_0010f948(D_3DF5A0, (char *)D_3669E0 + off);
                i++;
            }
        } while (D_366BE0[i * 0x54] != 0);
    }
    FUN_0010f948(D_3DF5B0);
    if (D_366BE0[0] != 0) {
        p = D_366BE0;
        q = D_366BE0;
        do {
            h = *(int *)(p + 0x50);
            if (h == 1) {
                if (FUN_00115fe8(q, 0, 0) > 0) {
                    sys_createPowerOffThread();
                }
            } else if (h == 2) {
                while (FUN_00115fe8(q, 0x5a, D_3DF480) < 0) {}
            } else if (h == 3) {
                while (FUN_00115fe8(q, 0x16, D_3DF4E0) < 0) {}
            } else {
                while (FUN_00115fe8(q, 0, 0) < 0) {}
            }
            p += 0x54;
            q += 0x54;
        } while (*p != 0);
    }
    while (FUN_001a7f60() < 0) {}
    FUN_0010f948(D_3DF5D0);
}
