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

void setSceneId(unsigned short id);   /* 0x1A0530 */
void scene_setNext(SceneFn fn);       /* 0x156340 */
void scene_change(SceneFn fn, int p); /* 0x155DA0 */
#endif
