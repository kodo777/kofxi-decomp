/* Declarations shared by the decompiled sources. Names come from config/symbol_addrs.txt (== calib/symbols.tsv for the ones we named). */
#ifndef SYMBOLS_H
#define SYMBOLS_H
typedef void (*SceneFn)(int);

/* scene state (bss) */
extern unsigned short g_sceneId;      /* 0x9BDAB0 */
extern unsigned short g_prevSceneId;  /* 0x9BDAA8 */
extern unsigned char  g_9bd9d0;       /* 0x9BD9D0, cleared on every scene change */
extern unsigned char  g_92f360;
extern unsigned char  g_9ba220;
extern int            g_9ba228;
extern signed char    g_92f340;
extern unsigned char  g_9e9780;       /* 0x9E9780 */
extern unsigned char  g_9bdad8;       /* 0x9BDAD8 */
extern unsigned char  g_9bda58;       /* 0x9BDA58 */
extern unsigned char  g_9bda59;       /* 0x9BDA59 */
extern unsigned char  g_9bdae0;       /* 0x9BDAE0, flag byte */
extern unsigned char  g_9bb578;       /* 0x9BB578 */
extern unsigned short g_9bb690;       /* 0x9BB690 */
extern SceneFn        g_92f78c;       /* set by scene_setNext */
extern int            g_92f788;       /* set by FUN_00156380 */

/* scene 0x202 state block (bss 0x1DDE7D8..0x1DDE820) */
extern int            g_1dde7d8;
extern int            g_1dde7e8;
extern int            g_1dde7f8;
extern int            g_1dde800;
extern int            g_1dde808;
extern unsigned char  g_1dde818;
extern unsigned char  g_1dde820;

void setSceneId(unsigned short id);   /* 0x1A0530 */
int  scene_setNext(SceneFn fn);        /* 0x156340: stores the next-scene callback in g_92f78c, returns 1 */
int  FUN_00156380(int v);              /* 0x156380: stores v in g_92f788, returns 1 */
void FUN_00156350(int a, SceneFn b);   /* 0x156350: FUN_00156380(a); scene_setNext(b); */
void scene_change(SceneFn fn, int p); /* 0x155DA0 */
#endif
