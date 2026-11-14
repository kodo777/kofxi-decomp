#include "symbols.h"
#include "camera.h"
#include "stage.h"

typedef struct { char pad[16]; int data; } Task;
extern char s_3dd0b0[], s_3dd0b8[], s_3dd0c0[], s_3dd0d0[];
extern Task *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_00152cc0(void);
extern void FUN_00152c60(void);
extern void FUN_00152e00(void);
extern void FUN_00151110(Task *);
extern void FUN_00151820(Task *);
extern void FUN_001541c0(int);
extern void FUN_00151a70(void);
extern void FUN_00153ec0(void);
extern void FUN_00153930(void);
extern void FUN_00154190(void);

/* FUN_00150cc0 0x150CC0, 432 bytes */
void FUN_00150cc0(void)
{
    Task *t;
    g_92f348 = 0;
    if (g_stageId < 9) {
        g_9bda20 = 0;
        FUN_00152b10();
        FUN_00152cc0();
        g_cam.homeX = g_stage.rangeX - 320;
        g_cam.homeY = g_stage.rangeY - 240;
        FUN_00152c60();
        FUN_00152e00();
        t = task_create(FUN_00151a70, s_3dd0b0, 39, 4, 0);
        FUN_00151110(t);
        FUN_00151820(t);
        if (g_stageId == 3) {
            t = task_create(FUN_00153ec0, s_3dd0b8, 39, 2008, 0);
            if (t) FUN_001541c0(t->data);
        }
        if (g_stageId == 4) {
            task_create(FUN_00153930, s_3dd0c0, 39, 0, 0);
        }
    } else {
        g_9bda20 = 1;
        FUN_00152b10();
        FUN_00152cc0();
        g_cam.homeX = g_stage.rangeX - 320;
        g_cam.homeY = g_stage.rangeY - 240;
        task_create(FUN_00151a70, s_3dd0b0, 39, 4, 0);
        task_create(FUN_00154190, s_3dd0d0, 39, 0, 0);
    }
}
