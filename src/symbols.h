/* Declarations shared by the decompiled sources. Names come from config/symbol_addrs.txt (== calib/symbols.tsv for the ones we named). */
#ifndef SYMBOLS_H
#define SYMBOLS_H
/* Project-wide original setting: string literals in .rodata (one section per string, deduplicated per file, in order of
   first use). Set here, not with -str readonly on the command line, which shifts register allocation (docs/BUILD-DESIGN.md). */
#pragma readonly_strings on
#include "gamemode.h"
#include "settings.h"
#include "scene.h"
#include "charres.h"
#include "practice.h"
#include "stage.h"
#include "sidework.h"
#include "task.h"
#include "actor.h"
#include "discfile.h"
#include "padslot.h"
#include "njtex.h"
#include "result.h"
#include "hud.h"
#include "gfx.h"
typedef void (*SceneFn)(int);

/* scene state (bss) */
extern unsigned short g_sceneId;      /* 0x9BDAB0 */
extern unsigned short g_prevSceneId;  /* 0x9BDAA8 */
extern unsigned char  g_415cc0;       /* 0x415CC0 */
extern short g_415cc8;                /* 0x415CC8 */
extern short g_415cca;                /* 0x415CCA */
extern unsigned short g_415ccc;               /* 0x415CCC */
extern unsigned short g_415cce;               /* 0x415CCE */
extern char  g_415cd0;                /* 0x415CD0 */
extern unsigned char  g_415d40[];   /* 0x415D40: the character loaded in each member sound bank slot (0xFF: none) */
extern unsigned char  g_415d41;       /* 0x415D41 */
extern unsigned char  g_9bd9d0;       /* 0x9BD9D0, cleared on every scene change */
extern char *g_9eb7d8;                /* 0x9EB7D8, base of offset table */
extern int g_1ddea78;                 /* 0x1DDEA78 */
extern unsigned char g_9becb8[];      /* 0x9BECB8 */
extern int g_1da47a0;                /* 0x1DA47A0 */
extern int g_1da479c;                 /* 0x1DA479C */
extern int g_1da4798;                 /* 0x1DA4798 */
extern int g_1da4794;                 /* 0x1DA4794 */
extern unsigned short *g_1da4790;                /* 0x1DA4790 */
extern int g_1da4780;                 /* 0x1DA4780 */
extern int g_1dcf398;                /* 0x1DCF398 */
extern unsigned int g_1dde4c0[16];   /* 0x1DDE4C0 */
extern char g_1dde700[];             /* 0x1DDE700 */
extern int g_1dde900;               /* 0x1DDE900 */
extern char *g_1ddea38;               /* 0x1DDEA38 */
extern char *g_1ddea48;               /* 0x1DDEA48 */
extern char *g_1ddea30;               /* 0x1DDEA30 */
extern char *g_1ddea40;              /* 0x1DDEA40 */
extern int g_1dde8f8;                 /* 0x1DDE8F8 */
extern unsigned char  g_9ba220;
extern int            g_9b47c0;
extern unsigned char  g_9b47d0;
extern int            g_9ba228;
int  pad_isAnyActiveButtonPressed(void);           /* 0x176930 */
void FUN_0017b9c0(int a);             /* 0x17B9C0 */
extern int            g_9bd560;
extern unsigned char  g_9ba230;
extern char           g_9ba240[];
extern signed char    g_stageId;
extern unsigned char  g_9bd9b0;
extern int            g_1dfbec0;
extern int            g_9bea38;         /* 0x9BEA38 */
extern int            g_9bea3c;         /* 0x9BEA3C */
extern unsigned char  g_gameMode;      /* 0x9E9780 */
#include "records.h"
extern RankRowShort g_92ec50[];      /* 0x92EC50 */
extern RankRowShort g_92ecd0[];      /* 0x92ECD0 */
extern RankRow g_92ed50[];      /* 0x92ED50 */
extern RankRow g_92edf0[];      /* 0x92EDF0 */
extern RankRow g_92ee90[];      /* 0x92EE90 */
extern unsigned char  g_9cb286;      /* 0x9CB286 */
extern unsigned char  g_9e9720;       /* 0x9E9720 */
int  actor_checkThrowEscape();            /* 0x169CD0 */
extern unsigned char  g_4158a0[];     /* 0x4158A0 */
extern unsigned char  g_9bdad8;      /* 0x9BDAD8 */
extern unsigned char  g_9bdae0;       /* 0x9BDAE0, flag byte */
extern unsigned char  g_9bb578;       /* 0x9BB578 */
extern unsigned char  g_9bec90[];     /* 0x9BEC90 */
extern unsigned short g_9bb690;       /* 0x9BB690 */
extern SceneFn        g_92f78c;       /* set by scene_setNext */
extern int            g_92f788;       /* set by scene_setCurrent */
extern char           g_92f780[];     /* 0x92F780 */

/* scene 0x202 state block (bss 0x1DDE7D8..0x1DDE820) */
extern int            g_1dde7d8;
extern int            g_1ddea60;
extern int            g_1ddea64;
extern int            g_1ddea68;
extern int            g_1ddea74;
extern int            g_1ddea7c;
extern int            g_1dde7e8;
extern int            g_1dde7f8;
extern int            g_1dde800;
extern int            g_1dde808;
extern int            g_1dde8c8;
extern unsigned char  g_1dde818;
extern unsigned char  g_1dde820;
extern int            g_1dde7c0;
extern int            g_1dde7c8;
extern int            g_1dde7d0;
extern int            g_1dde7e0;
extern unsigned char  g_1dde810;
extern float          g_1dfbf28;

extern unsigned char  g_9bdab8[];     /* 0x9BDAB8, per-slot bytes */
extern unsigned char  g_9bdb00;       /* 0x9BDB00, per-slot bit mask */
extern unsigned char  g_9bdb08;      /* 0x9BDB08, per-slot pending bits */
extern unsigned char  g_1d11500;     /* 0x1D11500 */
extern unsigned char  g_9bdac0[];     /* 0x9BDAC0, per-slot bytes */
extern unsigned char  g_9bda90[];     /* 0x9BDA90, per-slot bytes */
void side_clearSlot(int slot);          /* 0x1A0400 */
void side_hideEntryPrompts(void);              /* 0x1A0CF0 */
void scene_NameEntryExit(int p);             /* 0x17C040 */
void side_resetRecord(int slot);         /* 0x19FFC0 */

extern char g_1cc2180[], g_1cc1e80[];  /* 0x1CC2180, 0x1CC1E80 */
extern int g_1cb0ce0[], g_1cb0cb0[];   /* 0x1CB0CE0, 0x1CB0CB0 */
void FUN_001014c8(void *p, short a, int b, int c, int d, int e, int f, int g);
void gfx_resetUiPacketPtr();
int  obj_createScriptTask(unsigned short a, unsigned short b, unsigned short c, short d, short e, int f);
void gfx_clearUiQuadQueue(void);
int director_spriteStopChild(void *p);          /* 0x328240 */
void FUN_00204890(void);
void FUN_00204490(void);
void stage_requestDraw(void);
Task *director_createCtrlTask(int a, int b, int c);  /* 0x323890 */

/* entry pool (task_initPool) */
typedef struct Ent { char pad[0x22]; char f22; char pad2[0x34 - 0x23]; } Ent;
typedef struct Blk { int a; int b; } Blk;
extern Ent            g_9b0be0[256];  /* 0x9B0BE0 */
extern Ent           *g_9b07e0[256];  /* 0x9B07E0 */
extern struct Task   *g_9affd0[256][2];  /* 0x9AFFD0, per-id task list head/tail */
extern Blk            g_92f7c0;       /* 0x92F7C0 */
extern Blk           *g_92f7b8;       /* 0x92F7B8 */
extern unsigned short g_9b07d0;      /* 0x9B07D0 */
void *mem_setWords(void *dst, int v, int n);  /* 0x19F5B0 */

void setSceneId(unsigned short id);   /* 0x1A0530 */
int  scene_setNext(SceneFn fn);        /* 0x156340: stores the next-scene callback in g_92f78c, returns 1 */
int  scene_setCurrent(int v);              /* 0x156380: stores v in g_92f788, returns 1 */
void scene_setCurrentAndNext(int a, SceneFn b);   /* 0x156350: scene_setCurrent(a); scene_setNext(b); */
void scene_change(SceneFn fn, int p); /* 0x155DA0 */
void scene_resetSystems(void);               /* 0x155940 */
void scene_CharaSelectRelease(void);               /* 0x131c70 */
extern void s_3515d0(void);              /* 0x3515D0 */
void sys_swapIopModules(void);   /* 0x1A39A0 */
void scene_HowTo(int p);              /* 0x329840 */
extern unsigned char g_9e9738;        /* 0x9E9738 */
void scene_CharaSelect(int p);         /* 0x130EE0 */
extern int            g_1da2a00;
extern int            g_1da2a04;
extern int            g_1da2a08;
extern int            g_1da2a0c;
extern char           s_3def10[];     /* 0x3DEF10 */
extern char           s_3660a8[];     /* 0x3660A8 */
extern unsigned short g_3660ac;       /* 0x3660AC */
extern short          g_3660b2;       /* 0x3660B2 */
extern char           g_9bd540[];     /* 0x9BD540 */
int  gfx_registerImageStub(char *a, char *b);  /* 0x19F750 */
void gfx_setPaletteFormatStub(int a);             /* 0x19F330 */
void gfx_uploadPaletteStub(int a, int b, char *c);  /* 0x19F320 */
void scene_TitleMenuExit(int a);              /* 0x17B830 */
extern char g_9bd538[];                /* 0x9BD538 */
extern char s_366230[];                /* 0x366230 */
extern char s_366220[];                /* 0x366220 */
extern char s_366150[];                /* 0x366150 */
extern char s_366148[];                /* 0x366148 */
extern float g_3636f0[];               /* 0x3636F0 */
extern float g_363790[];               /* 0x363790 */
void gfx_drawString(char *p, char *q, float a, float b, int e, int f, float c, float d, int g, int h); /* 0x1788C0 */
void gfx_setStringColor(int a);           /* 0x19B800 */
extern unsigned char  g_9bace8;       /* 0x9BACE8 */
extern unsigned char  g_4155d8;       /* 0x4155D8 */
extern unsigned char  g_4155d0;       /* 0x4155D0 */
extern char           g_92f7a2[];     /* 0x92F7A2 */
extern char           g_92f7b1;       /* 0x92F7B1 */
void FUN_0012a598(char *dst, char *src, int n);  /* 0x12A598 */
void gfx_setFadeColors();  /* 0x31E7F0 */
void task_initPool(void);              /* 0x155A10 */
void task_destroy(void *t);      /* 0x155CA0 */
void slots_resetGlobals(void);              /* 0x14CC60 */
void slots_releaseAll(void);              /* 0x14D1F0 */
extern unsigned char g_35e060;    /* 0x35E060 */
extern int g_92ea20;    /* 0x92EA20 */
void slots32_release(void);              /* 0x197F80 */
void gfx_stopTextureLoadStub(void);              /* 0x19F540 */
void gfx_swapQueue(void);              /* 0x303640 */
void FUN_003036c0(void);
void FUN_003036e0(void);
void gfx_resetKeyedTable(void);
void gfx_clearPrimQueue(void);
extern unsigned char  g_9bd9a8;       /* 0x9BD9A8 */
extern unsigned char  g_9bd3a8;       /* 0x9BD3A8 */
extern int            g_3663c0;       /* 0x3663C0 */
extern unsigned char  g_1dc03d8;      /* 0x1DC03D8 */
extern int            g_3663c8;       /* 0x3663C8 */
extern unsigned short g_415a98;       /* 0x415A98 */
extern unsigned char  g_35c550[][10]; /* 0x35C550, 10-byte entries */
extern int            g_9ba200;       /* 0x9BA200 */
extern int            g_9ba204;       /* 0x9BA204 */
extern int            g_9ba208;       /* 0x9BA208 */
extern int            g_9ba20c;       /* 0x9BA20C */
extern int            g_debugFlags;       /* 0x9BA210 */
void side_clearDamageRecords(void);              /* 0x1760D0 */
extern unsigned short g_9bec80;       /* 0x9BEC80 */
extern unsigned short g_9bec78;       /* 0x9BEC78 */
extern unsigned short g_9e9718;       /* 0x9E9718 */
int  net_getMatchRule(void);              /* 0x342E60 */
extern char           g_9eb900[];     /* 0x9EB900, 8000 bytes */
extern char           g_9eb8a0[];     /* 0x9EB8A0, 80 bytes */
extern int           *g_9eb8f0;       /* 0x9EB8F0 */
extern char           g_9ed840[];     /* 0x9ED840 */
void *FUN_001272d8(void *p, int v, int n);  /* 0x1272D8 */
int  *pool_allocSlot9eb900(void);             /* 0x1A49D0 */
void  pool_clearSlotTables(int a, void *b);   /* 0x1A5870 */
extern int            g_1dedd90;      /* 0x1DEDD90 */
extern unsigned char  g_1de4308;      /* 0x1DE4308 */
extern int g_1de4350;      /* 0x1DE4350 */
extern int g_1de4358;      /* 0x1DE4358 */
extern int g_1de4360;      /* 0x1DE4360 */
extern int g_1de4378;      /* 0x1DE4378 */
extern int g_1de4370;      /* 0x1DE4370 */
void net_roomListReply(void);   /* 0x34ECB0 */
void FUN_0034f790(void);   /* 0x34F790 */
extern int g_1dfbe70;      /* 0x1DFBE70 */
extern int g_1ddeab8;      /* 0x1DDEAB8 */
extern int g_1dedd80;      /* 0x1DEDD80 */
void FUN_0034f690(void);   /* 0x34F690 */
extern char s_4052c0[];    /* 0x4052C0 */
extern int g_1dcf368;
extern char g_fightPackPaths[];
extern int g_3d40b0;                    /* 0x3D40B0 */
int file_loadCompressedToNewBlock(void *p, int a);
void file_setPackSlot(int idx, int val);
extern int g_1dcf380,g_1dcf384, g_1dcf388, g_1dcf38c, g_1dcf390, g_1dcf394;
extern int g_hitReactionTable, g_9bb850, g_9bb848, g_9bbbf8, g_9bbbf0, g_9bbc00;
extern int g_9bbc10[3][4];   /* 0x9BBC10, 12 ints at 4-byte spacing (one object, not 8-aligned slots); file_clearResGroup(i) clears row 2-i, snd_getGroup0SeTable returns [2][0] (layout confirmed, meaning unknown) */
extern int g_411d10, g_9bd4d8, g_9bd4e0;
extern unsigned char g_415d28;
void charRes_resetAll(void);   /* 0x18D430 */
void file_clearCharaCache(void);   /* 0x32D1E0 */
int file_clearLoadBuffers(void);   /* 0x18F460 */
int *side_getMemberTask(unsigned int a);  /* 0x189F20 */
extern int g_9bbb70[32];
void file_clearResGroup(int a);  /* 0x18D5A0 */
extern signed char    g_1dde8e8;
void menu_drawYesNoAt(int a, int b, int c);  /* 0x339E90 */
void pad_resetKeyConfigState(void);  /* 0x1A3180 */
extern unsigned char  g_9e9738;       /* 0x9E9738 */
extern unsigned short g_9bea20, g_9bea2c;
extern unsigned short g_9bea22;     /* 0x9BEA22 */
extern unsigned short g_9bea24, g_9bea30;
extern unsigned char g_9e9480;        /* 0x9E9480 */
extern unsigned short g_9bea2e;       /* 0x9BEA2E */
extern unsigned char  g_9e9770;       /* 0x9E9770 */
extern unsigned char  g_9e9758;       /* 0x9E9758 */
extern unsigned char  g_9e9750;       /* 0x9E9750 */
extern unsigned char  g_9e9760;       /* 0x9E9760 */
extern int            g_9be4a0;       /* 0x9BE4A0 */
extern int            g_9be498;       /* 0x9BE498 */
extern unsigned char  g_9e9748;       /* 0x9E9748 */
extern int            g_9bd590;       /* 0x9BD590 */
extern unsigned char  g_9e95c0;       /* 0x9E95C0 */
extern unsigned char  g_9e95c8;       /* 0x9E95C8 */
#endif
extern unsigned char g_unk_1cb0c70[];
extern int g_1cb0c80;
extern int g_1cb0c90;
extern unsigned short g_9cec80;
extern unsigned char g_3d1870[];
extern unsigned short g_1d11510, g_1d11518, g_1d11520, g_1d11528;
extern char s_4031d0[],s_4031e0[], s_4031f8[], s_403210[], s_403230[], s_403250[];
extern int g_9eb7f8;
extern int g_9eb800[];
extern int g_9eb850[];
extern unsigned char g_9bbc40[];         /* 0x9BBC40, 128 entries cleared to 0xFF with g_charSlot (charres.h) */
void charRes_clear(void *p);
extern char s_404d68[], s_404d70[], s_404d78[], s_404d80[];
void menu_drawText(int a, int b, char *c, int d);  /* 0x3396F0 */
extern char s_404d88[], s_404d90[], s_404da0[], s_404da8[];
void menu_drawTextCentered(int a, int b, char *c, int d);  /* 0x3397F0 */
extern int g_9be8e0;
extern unsigned short g_9be8d2;
extern unsigned short g_9be8e4,g_9be8dc, g_9be984, g_9be97c;
extern char g_9be8cb[], g_9be96b[];
void FUN_0011da08(int a, int b, char *c);  /* 0x11DA08 */

extern char g_9e8b10, g_9e8fc4, g_9e8af0, g_9e8afc;
void practice_clearInputPlayFlags();  /* 0x33BA10 */
extern int g_9bda20;
extern float g_92f130[][6], g_92f134[][6];
extern unsigned short g_92f348;
extern unsigned char g_92f120;
extern unsigned char g_9bd9c8;
extern int g_1d31e50;
extern int g_1d31eb0;
extern int g_1d11dd0;
extern int g_1d31eb4;
extern int g_1d31eb8;
extern int g_1d31ebc;
extern char g_1d31f40[];
extern void FUN_00103cc0(void *p);
extern void FUN_00103a48(void *a, void *b, float *c);
extern char g_1d31e70[];
extern int g_1d34790;
extern int g_1d34788;
extern int g_1d34780;
extern int g_1d34748;
extern int g_1d34740;
extern int g_1d34738;
extern int g_1d34770;
extern int g_1d34768;
extern int g_1d34760;
extern int g_1d34758;
extern int g_1d34750;
extern int g_1d34730;
extern int g_1d34728;
extern int g_1d34720;
extern void stage_calcNodeTransforms(int *p, int v);
extern char s_3dd148[];
void pool_resetSlots9eb900(void);
void file_resetSceneResources(void);
int FUN_00152b10(void);
void FUN_001297c8();
int heap_allocFirstFit64(int a);
int file_loadDataSync(void *a, int b);
void stage_parseStageData(void);              /* 0x309630 */
void stage_parseModelData(void);
extern signed char    g_9cb26b;      /* 0x9CB26B */
extern int            g_35e0e0[];     /* 0x35E0E0 */
extern unsigned char  g_415598;       /* 0x415598 */
extern signed char    g_361f10;       /* 0x361F10 */
extern int            g_9b47a8;       /* 0x9B47A8 */
extern unsigned char g_9baf65;  /* 0x9BAF65 */
extern unsigned char g_9bd4b0;  /* 0x9BD4B0 */
extern int g_1d4d930;                 /* 0x1D4D930 */
extern int g_1d11d40;                /* 0x1D11D40 */
extern int g_1d11df0;                 /* 0x1D11DF0 */
extern int g_1d31e58;                 /* 0x1D31E58 */
extern unsigned char  g_1dc0378[];       /* 0x1DC0378 */
extern unsigned char  g_1dc0379;         /* 0x1DC0379 */
extern unsigned char  g_1dc037a;         /* 0x1DC037A */
extern unsigned char  g_1dc037b;         /* 0x1DC037B */
extern unsigned char  g_1dc03f0;      /* 0x1DC03F0 */
extern unsigned short g_1de4310;     /* 0x1DE4310 */
extern unsigned short g_1dfbe90;    /* 0x1DFBE90 */
extern struct { char pad[0x59]; unsigned char flag; } *g_9bd0c8; /* 0x9BD0C8 */
extern float g_9bd580; /* 0x9BD580 */
extern int g_1c09be0; /* 0x1C09BE0 */
extern char g_1c0a210[]; /* 0x1C0A210 */
extern char g_403d78[];
extern char g_70000060[];
extern char g_70000000[];
extern char g_1c0a090[]; /* 0x1C0A090 */
extern int g_1c09be4; /* 0x1C09BE4 */
extern int g_1c09be8; /* 0x1C09BE8 */
extern unsigned int g_1c0a060; /* 0x1C0A060 */
extern unsigned char  g_1c0a450[];   /* 0x1C0A450 */
extern int            g_1c0a458;    /* 0x1C0A458 */
extern int            g_1c0a490;     /* 0x1C0A490 */
extern int g_1c0a4b0;/* 0x1C0A4B0 */
extern int g_1c0a4a8; /* 0x1C0A4A8 */
extern int g_1c0a4a0; /* 0x1C0A4A0 */
extern int g_1c0a070; /* 0x1C0A070 */
extern __int128 *g_1c0a478; /* 0x1C0A478 */
extern __int128 *g_1c0a470; /* 0x1C0A470 */
extern int g_1c0a078; /* 0x1C0A078 */
extern __int128 *g_1c0a468; /* 0x1C0A468 */
extern __int128 *g_1c0a460; /* 0x1C0A460 */
extern int g_1c0a068; /* 0x1C0A068 */
extern __int128 *g_1c0a488; /* 0x1C0A488 */
extern __int128 *g_1c0a480;/* 0x1C0A480 */
extern void *g_1d11dc0;          /* 0x1D11DC0 */
extern unsigned short g_1d11db0;          /* 0x1D11DB0 */
extern char g_700000d0[];         /* 0x700000D0 */
extern int g_3c07e0[];                /* 0x3C07E0 */
extern char *g_1d4d950;         /* 0x1D4D950 */
extern char g_1d4d970[];          /* 0x1D4D970 */
extern int g_1da4380[];           /* 0x1DA4380 */
extern int g_1da2a90;             /* 0x1DA2A90 */
extern char *g_1da2a98;           /* 0x1DA2A98 */
extern char g_1da2ab0[];          /* 0x1DA2AB0 */
extern struct { unsigned short v; unsigned short pad; } g_1dcf028[]; /* 0x1DCF028 */
typedef struct { int a; int b; short c; int d; short e; int f; } T_1dcd810;
extern T_1dcd810 g_1dcd810[256];        /* 0x1DCD810, 24-byte records */
extern char g_1dcc410[];               /* 0x1DCC410, 20-byte records */
unsigned short director_getBankBase(int i);
typedef struct { unsigned short v; unsigned short w; } T_1dcf018;
extern T_1dcf018 g_1dcf018[]; /* 0x1DCF018 */
typedef struct { float f; char pad[20]; } T1dc9420;
extern T1dc9420 g_1dc9420[]; /* 0x1DC9420, 24-byte entries */
extern int g_1ddfe40;                 /* 0x1DDFE40 */
extern int g_1ddfe48;                 /* 0x1DDFE48 */
extern char s_35e7b8[];
extern char *g_92ef88;               /* 0x92EF88, base of u16 offset table */
extern char *g_92ef80;                /* 0x92EF80, base of u16 offset table */
extern signed char g_ctype_tbl[];          /* 0x3DD6E8 */

extern signed char g_9bd4f8;
extern int g_9bd520, g_9bd524, g_9bd528, g_9bd52c; /* 0x9BD520.. */
extern char s_3def18[];
extern float g_9e9790; /* 0x9E9790 */
extern float g_9e9794; /* 0x9E9794 */
extern float g_9e9798; /* 0x9E9798 */
extern float g_trigTable360[]; /* 0x4037D0 */
extern float math_sinDeg(int a);
extern unsigned char g_1dc03e0; /* 0x1DC03E0 */
extern int g_1d4d918; /* 0x1D4D918 */
extern int g_1dcf02c; /* 0x1DCF02C */
extern int g_1dcf030; /* 0x1DCF030 */
extern short g_1dcf010; /* 0x1DCF010 */
extern unsigned short g_92ef30, g_92ef32, g_92ef34, g_92ef36, g_92ef38;
extern unsigned int g_9b47e0[];     /* 0x9B47E0, 2-bit counters, 16 per word */
extern unsigned char g_9bb830[]; /* 0x9BB830 */
extern unsigned char g_9bb831; /* 0x9BB831, separate symbol in original */
extern int g_363c40[]; /* 0x363C40 table of words, indexed by g_9bb830[i] & 0x7F */
extern void debug_printf(char *fmt, ...);   /* 0x1284A8: debug printf (formats such as "SOUND : [%1d:%02X] %s", "ADXF : ADXF_ReadNw Read Err!!") */
extern char *g_392090[];
extern char g_44f2c0[];             /* 0x44F2C0: the stage/common sound bank buffer, destination of the AFS reads (was named FUN_0044f2c0: data) */
extern char g_47b2c0[][0x46000];
extern char *g_415d48;              /* 0x415D48: next free byte of the common bank area (set to 0x5072C0, advanced by each file loaded) */    /* 0x47B2C0: the member sound bank buffers, 0x46000 bytes each */
extern unsigned long file_loadAfsSync(unsigned short file, void *buf);   /* 0x392090: character names by chara id (Ash, Oswald, Shen, ...); the sound-bank debug print (snd_*) */
extern unsigned short g_39a390[284];

typedef struct N30d680 { char pad[0x24]; unsigned flags; } N30d680;
typedef struct L30d680 { char pad[0xc]; struct L30d680 *next; N30d680 *node; } L30d680;
extern L30d680 *g_1d34778;  /* 0x1D34778 */
extern int *g_1d50990;               /* 0x1D50990 */
extern int g_1d4d920;                /* 0x1D4D920 */
extern unsigned short *g_92ef78;      /* 0x92EF78 */
extern unsigned char g_1dde86f;       /* 0x1DDE86F */
extern unsigned char g_1dde871;       /* 0x1DDE871 */
extern int practice_needsFightReload(void);
extern unsigned char  g_9bec50[];     /* 0x9BEC50 */
extern int g_comOpGroupLast[]; /* 0x3DCB70 */
extern int g_92eff0[]; /* 0x92EFF0 */
extern unsigned int g_92f0f8; /* 0x92F0F8 */
extern unsigned int g_92f0f0; /* 0x92F0F0 */
extern void stage_drawObjectParts(int);
extern int *g_9b3fe0[]; /* 0x9B3FE0 */
extern unsigned char g_9b4060; /* 0x9B4060 */

typedef int (*Fn160f80)(short *, int, int);
extern Fn160f80 g_361da0[16];

typedef int (*ShortFn)(void);
extern ShortFn g_365d00[]; /* 0x365D00 */
extern unsigned char  g_9bdaf0;       /* 0x9BDAF0 */
extern unsigned char g_3998d0[];      /* 0x3998D0 */
extern unsigned char g_39a5d0[]; /* 0x39A5D0, 280-entry char table */
extern int g_1d34520[128];            /* 0x1D34520 */
extern int g_1d33bb0;                 /* 0x1D33BB0 */
extern int g_1d4d938; /* 0x1D4D938 */
extern int g_1d4d928;     /* 0x1D4D928 */
extern int g_1d509c0[];   /* 0x1D509C0 */
extern int g_1d509c4;
extern int g_1d509c8;
extern int g_1d509d0[];
extern int g_1d50a10[];
extern int *g_1d50980;    /* 0x1D50980 */
extern int *g_1d50988;    /* 0x1D50988 */
extern char s_403770[];   /* 0x403770 */
extern int g_1d4d940; /* 0x1D4D940 */
extern char s_3d0950[];
extern unsigned short g_415c60; /* 0x415C60 */
extern unsigned char g_9b4610[]; /* 0x9B4610 */
extern unsigned char g_9b4540[]; /* 0x9B4540, 194 bytes */
extern int g_9ba798; /* 0x9BA798 */
extern int g_9ba7a0; /* 0x9BA7A0 */
extern short *g_9ba7b0; /* 0x9BA7B0 */
extern short g_3637f8; /* 0x3637F8 */
int cam_getEdgeSide(short *p);
void actor_startAfterimage(void *p, int a, int b, int c, int d, int e);
extern short g_9bcf50[12][12];        /* 0x9BCF50 */
typedef struct { int a; short b; short pad; } Ent1d1;
extern Ent1d1 g_1d11540[256]; /* 0x1D11540 */
extern short g_1d11530; /* 0x1D11530 */
extern unsigned char g_1d11d48;     /* 0x1D11D48 */
extern int g_1da29e0; /* 0x1DA29E0 */
typedef struct { char pad[0x110]; int a; void (*fn)(void *); } Ent1da;
extern Ent1da g_1da4df0[400]; /* 0x1DA4DF0 */
extern int g_1da29e8; /* 0x1DA29E8 */
extern int g_1da29f0; /* 0x1DA29F0 */
void FUN_00207f10(void *p);
extern Ent1da *g_1da47b0[400]; /* 0x1DA47B0 */
extern void gfx_drawStillCallback(void); /* 0x3079B0 */
extern int (*g_checkTable[12])(int, int); /* 0x362CA0 */
extern int g_9b9e00; /* 0x9B9E00 */
extern int g_9b9df8; /* 0x9B9DF8 */
extern int g_9b6dc8; /* 0x9B6DC8 */
extern int g_9b6dc0; /* 0x9B6DC0 */
extern int g_9b6bc0[128]; /* 0x9B6BC0 */
extern int g_9b6bb8; /* 0x9B6BB8 */
extern int g_9b6bb0; /* 0x9B6BB0 */
extern int g_9b6ba8; /* 0x9B6BA8 */
extern int g_9b6ba0; /* 0x9B6BA0 */
extern unsigned char g_363c60[];     /* 0x363C60 */
extern short          g_9bd198;       /* 0x9BD198 */
extern int            g_9bd1a0[];     /* 0x9BD1A0 */
extern int            g_9bd1a4[];     /* 0x9BD1A4 */
typedef void (*Fn141910)(void *, void *);
extern Fn141910 g_comOpCond[]; /* 0x35DD60 */
extern unsigned char  g_9bb570;       /* 0x9BB570 */
extern unsigned char  g_9bb580[];     /* 0x9BB580, stride 2 */
extern signed char    g_9bb600[];     /* 0x9BB600 */
extern void (*g_flagHandlers[32])(void *, int); /* 0x366240 */
extern void (*g_flagClearHandlers[32])(void *, int); /* 0x366340 */
extern void hud_drawCreditsStub();
extern void hud_drawCredits();
extern short g_9bda18;
extern unsigned char g_9e9490; /* 0x9E9490 */
extern unsigned char g_9e9488; /* 0x9E9488 */
extern unsigned char g_9e9498; /* 0x9E9498 */
extern unsigned char g_9e94f8; /* 0x9E94F8 */
extern unsigned char g_9e9500; /* 0x9E9500 */
typedef struct Node307 { struct Node307 *prev; struct Node307 *next; unsigned char *data; } Node307;
extern Node307 *g_nodeHead; /* 0x1D347A4 */
extern Node307 g_nodePool[]; /* 0x1D36280, 0x1610 bytes: 470 nodes + 8 pad (fun_00307f20 traps at n >= 470) */
extern unsigned char g_9b4538; /* 0x9B4538 */
extern unsigned char g_9b4530; /* 0x9B4530 */
extern float g_9b4534; /* 0x9B4534 */
typedef struct ListNode { struct ListNode *prev; struct ListNode *next; unsigned char *data; int pad[2]; } ListNode;
extern ListNode *g_listHead; /* 0x1D347B0 */
extern ListNode g_listPool[]; /* 0x1D34F40, 32 nodes (0x280; g_listPool2 follows). stage_parseSection5 writes [n + 1] before its ++n >= 32 test, so [32] lands on g_listPool2[0] */
extern unsigned char g_1dde890; /* 0x1DDE890 */
extern unsigned char g_1dde891; /* 0x1DDE891 */
extern unsigned char g_1dde892;
extern unsigned char g_1dde893;
extern unsigned char g_1dde894;
extern unsigned char g_1dde895;
extern unsigned short g_3d33b8[]; /* 0x3D33B8 */
extern unsigned short g_3d33d2[]; /* 0x3D33D2 */
extern float g_1ddea94;
extern float g_1ddea98;
extern float g_1ddea9c;
extern unsigned int g_1ddeaa8;
extern unsigned int g_1ddeaac;
extern unsigned char g_415bf8;          /* 0x415BF8, bitmask */
extern int g_1dde8d8;            /* 0x1DDE8D8 */
extern int g_1dde8f0;            /* 0x1DDE8F0 */
extern int g_1dde8d0;            /* 0x1DDE8D0 */
extern unsigned char g_1c09c20[]; /* 0x1C09C20, newline-separated text */

typedef struct RecNode { struct RecNode *prev; struct RecNode *next; unsigned char *rec; } RecNode;
extern RecNode *g_1d347a8;
extern RecNode g_recNodes[];
extern unsigned char *g_1d35998;
extern RecNode *g_1d347b8;
extern RecNode g_recNodesB[];
extern unsigned char g_92efdc, g_92efdd, g_92efde, g_92efdf, g_92efe0;
extern short g_92efe2, g_92efe4;
extern short g_92efd8, g_92efda;
typedef struct { int a, b, c, d, e; unsigned short f; } Ent9bb860; /* 24 bytes */
extern unsigned char g_9bb858; /* 0x9BB858 */
extern Ent9bb860 g_9bb860[32]; /* 0x9BB860 */
extern unsigned char g_1dde830[];      /* 0x1DDE830 */
extern unsigned char g_1dde858;        /* 0x1DDE858 */
extern unsigned char g_1dde859;
extern unsigned char g_1dde85a;
extern unsigned char g_1dde85b;
extern unsigned char g_1dde85c;
extern unsigned char g_1dde85d;
extern unsigned char g_1dde85e;
extern unsigned char g_1dde85f;
typedef struct { float v[2]; volatile unsigned char n[2]; char pad[14]; } S92f13c; /* 0x18 stride */
extern S92f13c g_92f13c[]; /* 0x92F13C */
typedef struct { volatile unsigned char n[2]; char pad[22]; } S92f144; /* 0x18 stride */
extern S92f144 g_92f144[]; /* 0x92F144 */
extern unsigned char g_92ef50; /* 0x92EF50 */
extern volatile signed char g_9bdb4e; /* 0x9BDB4E */
extern ListNode *g_listHead2; /* 0x1D347AC */
extern ListNode g_listPool2[]; /* 0x1D351C0 */
extern int g_362fd0[]; /* 0x362FD0 */
extern int g_1d33a20[32];            /* 0x1D33A20 */
extern int g_1d33aa0[32];            /* 0x1D33AA0 */
extern int g_1d33b20[32];            /* 0x1D33B20 */
extern unsigned char *g_1d33ba0;               /* 0x1D33BA0 */
typedef struct N308a20 { int pad0; struct N308a20 *next; struct { char pad[0xc]; int idx; char data[1]; } *obj; } N308a20;
extern N308a20 *g_1d347b4;           /* 0x1D347B4 */
extern short g_9bda78;           /* 0x9BDA78 */
extern short g_9bda7a;           /* 0x9BDA7A */
extern unsigned char g_9bdb10;   /* 0x9BDB10 */
extern unsigned char g_9cb258[]; /* 0x9CB258, 9-byte stride */
extern unsigned int  g_9e9478;   /* 0x9E9478 */
extern short g_366408[]; /* 0x366408 */
extern short g_366418[]; /* 0x366418 */
extern short g_366428[]; /* 0x366428 */
extern volatile unsigned char g_9cb280;    /* 0x9CB280 */
extern unsigned char g_9cb281;    /* 0x9CB281 */
extern unsigned char g_9cb282;    /* 0x9CB282 */
extern signed char g_9cb283;    /* 0x9CB283 */
extern signed char g_9cb284;    /* 0x9CB284 */
extern unsigned char g_9cb285;    /* 0x9CB285 */
extern unsigned short g_39a870; /* 0x39A870 */
extern unsigned short g_39a872; /* 0x39A872 */
extern unsigned short g_39a874; /* 0x39A874 */
extern unsigned short g_39a876; /* 0x39A876 */
extern unsigned char g_9bb820[];      /* 0x9BB820 */
extern unsigned char g_9bb828[];      /* 0x9BB828 */
extern unsigned int g_9b4528, g_9b452c;
extern short g_9b4510, g_9b4508; /* 0x9B4510, 0x9B4508 */

struct GsQ { unsigned a, b, c, d; };
extern struct GsQ * volatile g_1cc2480;  /* 0x1CC2480 packet write pointer */
extern struct GsQ g_1cc24a0[];  /* 0x1CC24A0 packet buffer */
extern char *stage_getParamSection(unsigned char idx);
extern int g_9bd588;  /* 0x9BD588 */
extern float g_9bd5a0[];  /* 0x9BD5A0 */
extern char g_1c0a4c0[];  /* 0x1C0A4C0 */
extern void FUN_00129f70();
extern char g_1de4380[];
extern int g_frameA;  /* 0x1DE4348 */
extern int g_9bd9c0;  /* 0x9BD9C0 */
extern void FUN_00343650(int);
int gfx_queuePrintfFormatted(int a, ...);  /* 0x19B810 */
extern char s_3df370[];     /* 0x3DF370 */
extern int g_411de0;  /* 0x411DE0 */
extern int file_getPackEntry(int, int);  /* 0x32C8B0 */
extern void file_cancelAsyncLoad(void *);  /* 0x163D80 */
extern char g_9b47d8[];  /* 0x9B47D8 */
extern char g_9b47c8;  /* 0x9B47C8 */
extern char g_9b47b8;  /* 0x9B47B8 */
extern void *g_9ba344;                    /* 0x9BA344 */
void sys_setMemoryLayout(int a);              /* 0x1A4610 */
void FUN_002fdfa0(void (*fn)(void));    /* 0x2FDFA0 */
void save_bootDetectCard(void);                /* 0x2FFF90 */
void FUN_002ffee0(void);                /* 0x2FFEE0 */
void FUN_002fff00(void);                /* 0x2FFF00 */
void save_autoDetectCard(void);                /* 0x2FF700 */
void save_autoDisableExit(void);                /* 0x2FF940 */
void func_003079C0(int);                /* 0x3079C0 (function-pointer-only target, no FUN_ name) */
void menu_showChoiceDefaultFirst(int, void (*)(void), void (*)(void)); /* 0x2FE1B0 */
void snd_init(void);                /* 0x14C2E0 */
void save_argBootDetectCard(void);                /* 0x300490 */
extern int g_9e9728;                    /* 0x9E9728 */
void FUN_00103ac8(void *p, void *q);   /* 0x103AC8 */
void FUN_00103740(void *p, void *q, float f);   /* 0x103740 */
extern int g_3d40a8;                    /* 0x3D40A8 */
int FUN_00221a58(int a);   /* 0x221A58 */
void net_disconnectStop(void);   /* 0x3463D0 */
extern int g_1ddeab8;                   /* 0x1DDEAB8 */
extern int g_1dedd80;                   /* 0x1DEDD80 */
void net_categorySelectInit(void);   /* 0x348830 */
void FUN_0020fe58(int a, int b, void *c, int d);   /* 0x20FE58 */
void net_setAwaitReplyNext(void *cb);   /* 0x347260 */
void net_serverSelectInitFresh(void);   /* 0x347410 */
void net_roomEnterAwaitReply(void);   /* 0x350940 */
void net_serverSelectInitKeepSel(void);   /* 0x347550 */
extern int g_9bda28;                    /* 0x9BDA28 */
int sys_getTimeDiff(int a, int b);   /* 0x19F5F0 */
int sys_getTimeMicros(void);   /* 0x19F600 */
extern signed char g_9bcf20;          /* 0x9BCF20 */
void side_setReady(void);             /* 0x1A0CC0 */
void scene_Id30AExit(int p);            /* 0x193A80 */

extern char s_3e68f0[];
extern char s_3e6960[];
extern char s_3e6910[];
extern char s_3e6930[];
extern unsigned char g_9cb268;  /* 0x9CB268 */
extern unsigned char g_9cb269;  /* 0x9CB269 */
extern unsigned char g_9cb26a;  /* 0x9CB26A */
extern unsigned char g_1ddfe25;  /* 0x1DDFE25 */
extern int      g_1dfbe9c;     /* 0x1DFBE9C */
extern SceneFn  g_1dfbea0;     /* 0x1DFBEA0 */
extern int      g_1dfbeb0;     /* 0x1DFBEB0 */
extern int      g_1dfbeb4;     /* 0x1DFBEB4 */
extern int      g_1dfbeb8;     /* 0x1DFBEB8 */
void FUN_00349970();           /* 0x349970 */
void FUN_0020a460(void);
void FUN_0020e910(int a, char *b, char *c);
void FUN_0020e310(char *a, char *b);
void FUN_0020a660(unsigned int mode, int a1);
void net_drawTextFitWidth(int a, int b, int c);
extern char s_3d4880[], s_3d49d0[];
extern int g_3d4050, g_3d4058;
extern char s_3d64c0[], s_3d6700[], s_3d6610[];
extern char s_3dd130[];
int file_loadCompressedDataSync();
extern int g_9b4798;  /* 0x9B4798 */
extern int g_9b47a0;  /* 0x9B47A0 */
extern char g_9b47b0; /* 0x9B47B0 */
extern int g_1c0a080;  /* 0x1C0A080 */
extern unsigned short g_39a880[][6];  /* 0x39A880 */
void FUN_0020d130(int x, int y, int a2, int a3, int a4, int a5, int a6);
void FUN_001b04a0();
void fx_runCommand();  /* 0x15C870 */
extern int g_4155e0[2];
extern char s_35c428[];
extern int *g_1ddea58;   /* 0x1DDEA58 */
extern char s_405000[], s_405020[], s_405040[], s_405060[], s_405080[];
extern int g_1ddea90;  /* 0x1DDEA90 */
extern int g_1ddeaa0;    /* 0x1DDEAA0 */
extern int g_1ddeaa4;    /* 0x1DDEAA4 */
void scene_GalleryViewerLoadPicture(int);  /* 0x341720 */
void scene_GalleryViewerFitPicture(void);  /* 0x3410B0 */
extern char g_1dedda0[];   /* 0x1DEDDA0 */
void FUN_0034aa00(void);  /* 0x34AA00 */
void fx_resetScreenDimState_2(void);  /* 0x15C2F0 */
void snd_loadActiveCharaBanks(void);  /* 0x14B030 */
void challenge_resetForRestart(void);  /* 0x353500 */
void side_setChallengeCpuTripleChara(void);  /* 0x13B720 */
void pause_close();  /* 0x305940; FUN_00343980 passes (lo, hi, flag) */
void scene_GamePlayFightSetup();  /* 0x30DA70, scene fn: takes the scene_change argument */
extern int g_415930, g_415934, g_415938, g_41593c, g_415940, g_415944, g_415948;  /* 0x415930.. */
extern char s_35d838[];  /* 0x35D838 */
extern int g_415cb0;  /* 0x415CB0 */
extern unsigned char g_415cb8;  /* 0x415CB8 */
extern char s_3dcf10[];  /* 0x3DCF10 */
extern char s_3dcf40[];  /* 0x3DCF40 */
extern unsigned char g_415d10;  /* 0x415D10 */
extern short g_1dcf350, g_1dcf352;
extern unsigned short g_1dcf354, g_1dcf356;
extern unsigned char g_1dcf358;
typedef struct { int pad[5]; int p14; } G9bd500;
extern G9bd500 g_9bd500; /* 0x9BD500 */
extern int g_9bd514; /* 0x9BD514 */
extern int g_9bda70; /* 0x9BDA70 */
void hud_drawStartPrompt(int a, int b, int c);
void hud_drawGameEntryPrompts();
void result_loadDemoFile(char *a);  /* 0x176DB0 */
int  result_isDataLoaded(void);    /* 0x1770C0 */
void result_resetLoadState(void);    /* 0x177F30 */
extern unsigned char g_9bda58[];  /* 0x9BDA58 */
extern unsigned char g_9bdaa0;    /* 0x9BDAA0 */
void FUN_0017c4c0(int a);         /* 0x17C4C0 */
extern char s_3e68b8[], s_3e68c8[], s_3e68d8[];
void FUN_0020dcf0(int a, int b, int c, int d, int e, unsigned short f);  /* 0x20DCF0 */
void FUN_0011f028(int a, int b, char *c, int d, int e, char *f); /* 0x11F028 */
void FUN_0011ed18(int a, int b, int *c);                         /* 0x11ED18 */
void menu_showChoiceDefaultSecond(int a, void (*f)(void), void (*g)(void));      /* 0x2FE270 */
void save_autoCheckCard(void);                                         /* 0x2FFB30 */
void save_autoAskDisable(void);                                         /* 0x2FFED0 */
extern char s_4030e0[];                                          /* 0x4030E0 */
extern char s_403110[], s_403130[];
void FUN_0020e790(int a, unsigned short *p, int c);              /* 0x20E790 */
int  net_stepPingPongBar(void);                                         /* 0x342D30 */
void FUN_00300eb0(int);                                          /* 0x300EB0 */
void net_kddiCheckCard(void);                                         /* 0x300BB0 */
extern char s_3d4680[], s_3d47f0[], s_3d4770[], s_3d4860[];
extern int g_1dfbdc8;  /* 0x1DFBDC8 */
void FUN_00154700(void);  /* 0x154700 */
void side_join(int);  /* 0x155780 */
void scene_ModeSetup(int);  /* 0x130B80 */
extern int g_39a928;
extern char g_39a938, g_39a939, g_39a93a;
extern float g_35dba0[6];  /* 0x35DBA0 */
extern float g_35dbc0[18]; /* 0x35DBC0 */
extern float g_35dc10[6];  /* 0x35DC10 */
extern float g_35dc30[9];  /* 0x35DC30 */
extern char g_39ab48[], g_1c0a4e0[], s_3ef9a8[], s_3ef9b8[];
void FUN_00225fd8(void *, void *, int);
void FUN_00225f58();
extern __int128 g_700000c0;       /* 0x700000C0 */
extern __int128 g_700001f0;       /* 0x700001F0 */
extern __int128 g_70000710;       /* 0x70000710 */
extern __int128 g_70000190;       /* 0x70000190 */
extern __int128 g_1d4d960;       /* 0x1D4D960 */
extern int g_1d4d948;            /* 0x1D4D948 */
extern int g_9be688;            /* 0x9BE688 */
void FUN_00102810(int, void *);
extern int g_1c0a498;            /* 0x1C0A498 */
void FUN_0010cee0();
void gfx_resetStillPacket(void);
typedef __int128 Q128_1da;   /* was `typedef int Q128_1da __attribute__((mode(TI)))`: the same type to CodeWarrior (make verify), and gcc -m32 has no TImode */
extern volatile unsigned int g_1000a000;  /* 0x1000A000 */
extern Q128_1da g_1da2aa0;  /* 0x1DA2AA0 */
void challenge_resetUiState(void);
void challenge_closeBarsTask(int);
extern volatile unsigned short g_9bec44;  /* 0x9BEC44 */
extern char g_4158a8;  /* 0x4158A8 */
extern int g_1da2a10;  /* 0x1DA2A10 */
extern short g_1da42c0[];  /* 0x1DA42C0 */
void gfx_resetPrintPacket(void);
void gfx_flushPrintPacket(void);
void gfx_appendPrintGlyph(short *p);
extern char s_4045d0[];             /* 0x4045D0 */
struct Ent34 { unsigned char b[34]; };
extern struct Ent34 g_9bece0[];  /* 0x9BECE0 */
extern struct Ent34 g_9bef90[];  /* 0x9BEF90 */
extern int g_92ef60, g_92ef68, g_92ef70;
extern int g_92ef90[];
extern char s_35e7c0[];
typedef struct { short v[32]; } Tbl3630a0;
extern Tbl3630a0 g_tbl_3630a0;
extern int FUN_00173330(int a, int b, int c);
extern unsigned char g_35c2f0[];
extern void gfx_loadCharaPalettePair(int, int, int, int, int);
extern char s_3df5f0[];
extern char s_3df610[];
extern char *volatile g_3d4098;
extern char s_9e9510[];
extern char s_3d7720[], s_3d7b50[], s_3d7950[], s_3d7c30[];
extern int g_1de42c0[];
extern void FUN_0020e500(int a, int b, char *c, unsigned short *d);
extern unsigned char g_9bdab9;
typedef struct { char *v; unsigned char k0; unsigned char k1; short pad; } KeyEnt8;  /* v: resource group name (string address) */
extern KeyEnt8 g_3dd770[];
extern char s_3ef8e0[];
extern char s_3ef8e8[];
extern char s_3ef8f0[];
extern char s_3ef900[];
extern int g_9bd50c, g_9bd530, g_9bd534, g_9bd4e8;
extern int g_9bd4f0;
extern unsigned char g_9bd578;
extern SceneFn g_1dfbe8c;extern unsigned short g_3d4c58[]; /* 0x3D4C58 */

/* 0x2066a0 */
extern char s_399e90[], s_399ea8[], s_399f14[], s_399f20[], s_39a028[];

/* practice_initSettingsMenu globals */
extern unsigned char g_1dde868, g_1dde869, g_1dde86a, g_1dde86b, g_1dde86c, g_1dde86d, g_1dde86e, g_1dde870, g_1dde872;
extern unsigned char g_9e94f0; /* 0x9E94F0 */
extern unsigned char g_1dfbea8; /* 0x1DFBEA8 */
extern unsigned char g_1dfbea9; /* 0x1DFBEA9 */
extern unsigned char g_1dfbeaa; /* 0x1DFBEAA */
extern unsigned char g_1dfbeab; /* 0x1DFBEAB */
extern char s_4050c0[];   /* 0x4050C0 */
extern char s_4052e0[];   /* 0x4052E0 */
extern char g_1d31f00[];
extern char g_1d31ec0[];
extern char g_1d21e50[];
extern int g_1d21e18, g_1d21e30, g_1d21e10;
void FUN_00103418(void *, void *, void *);
void FUN_00309ca0(void *, void *, int, int);
void stage_uploadMeshTexture(int);
extern signed char g_415c68;
extern unsigned char g_3dc750[], g_3dc758[], g_3dc760[];
int com_rollGroundScriptClass(void);
int com_rollAirScriptClass(void);
float rand_unitFloat(void);
extern void (*g_tbl_363b40[])(int, int); /* 0x363B40 */
extern SceneFn g_tbl_363bc0[];           /* 0x363BC0 */
extern unsigned short g_9bb838; /* 0x9BB838 */
extern char g_35e990[];         /* 0x35E990 */
extern unsigned char g_9bea00[][4];/* 0x9BEA00, 4-byte stride */
void FUN_00206190(void *, void *, int, int, int);
extern signed char *g_39a2a0[]; /* 0x39A2A0 */
extern signed char g_39a240[];  /* 0x39A240 */
extern signed char g_39a248[];  /* 0x39A248, 3-byte stride */
extern int            g_1ddeac0;      /* 0x1DDEAC0 */
extern int            g_1ddeac8;      /* 0x1DDEAC8 */
extern signed char    g_1ddfe7b;      /* 0x1DDFE7B */
extern unsigned short g_1ddfe72;      /* 0x1DDFE72 */
void FUN_0020db00(int a, int b, char *c);
extern char s_3d53d0[];
extern char s_3d5670[];
extern char s_3d56f0[];
extern char s_3d5580[];
extern char s_3d57e0[];
extern char s_3d5830[];
extern char s_3d5880[];
extern int (*g_scriptOpTable[])(unsigned short *, void *, void *);  /* 0x3D1720 */
extern char g_3d3830[];                /* 0x3D3830, stride 12 */
extern unsigned char g_3d3e98[];       /* 0x3D3E98 */
extern unsigned char g_3d3ea0[];       /* 0x3D3EA0 */
extern int  file_loadFileToNewBlock(char *, int);   /* 0x32CF10 */
extern void director_registerSpriteBank(int, int, char *, char *, char *, int, int);  /* 0x3221B0 */
extern void file_freeLoadSlots(void);       /* 0x18F5A0 */
extern void file_resetLoadStatus(void);       /* 0x197FF0 */
extern int  g_1dc0390;                /* 0x1DC0390 */
extern int  g_1dc03f8[];              /* 0x1DC03F8 */
extern int  g_1dc0400[];              /* 0x1DC0400 */
extern char s_3d0a20[];               /* 0x3D0A20 */
extern char s_3d0a30[];               /* 0x3D0A30 */
extern signed char g_93f338;          /* 0x93F338 */
extern char s_3dd600[], s_3dd610[], s_3dd620[], s_3dd630[], s_3dd640[];
extern char s_3dd650[], s_3dd660[], s_3dd670[], s_3dd680[], s_3dd690[];
extern int *volatile g_1dc0370;  /* 0x1DC0370 */
extern __int128 g_70000160;      /* 0x70000160 */
typedef struct { int val; unsigned char id, var, kind, pad; } CharTblEnt;
extern CharTblEnt g_loadTbl[];
extern char g_3de670[], g_3dd858[];
extern int g_sizeTbl[];
extern signed char g_flagTbl[];
extern int g_363e60[]; /* 0x363E60 */
extern signed char g_9bda00; /* 0x9BDA00 */
extern float g_363760[];   /* 0x363760 */
extern float g_363770[]; /* 0x363770 */
extern char s_366158[];    /* 0x366158 */
extern char g_3660c0[][8]; /* 0x3660C0, 8-byte stride strings */
extern unsigned char g_9b9e58; /* 0x9B9E58 */
extern short g_9bda80;     /* 0x9BDA80 */
extern short g_9bda82;     /* 0x9BDA82 */
extern short stage_getParallaxScroll(int, int);
extern void math_rotatePointAroundPivot(float *, float *, int *, float *);
extern char g_1d31f80[], g_1d31fc0[];
extern float g_3c06d0[], g_3c0700[];
extern float g_3c06e0, g_3c06f0, g_3c06f4;
extern volatile float g_3c06e4;
extern char g_1d32000[], g_1d32040[], g_1d32080[];
extern void FUN_00104320(void *, float, float, float, float, float, float, float, float, float);
extern void FUN_00104148(void *, void *, void *, void *);
extern void FUN_001039e0(float, void *, void *);
extern void FUN_00103d90(float, void *, void *);
extern void FUN_00103f78(float, void *, void *);
extern void FUN_00103e80(float, void *, void *);
extern void stage_getScaledNodePos(char *, char *);
extern char s_35c960[], s_35d470[], s_3642b0[];
extern short g_9b4482, g_9b4484, g_9b4486, g_9b4488;
extern unsigned short FUN_003250e0(int, unsigned short);
extern void FUN_00323c60(float *, short, short, float, short, short, unsigned short, unsigned short, int, unsigned short);
extern void FUN_00324000(float *, short, short, short, short, short, short, unsigned short, float, unsigned short, int);
extern void director_setQuadAlpha(unsigned int *, unsigned char);
extern void FUN_0031ad50(int, int, int, int, float, float, float, int, int, int, int, int, int, int, unsigned short, int);
extern void FUN_0031b0d0(int, float, float, float, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0031b310(void *, int, int, int);
extern void cam_updateView(void);
extern char s_366118[], s_366120[], s_366128[], s_366130[]; /* 0x366118.. */
extern char g_364c70[][8];   /* 0x364C70 */
extern char s_3de8c8[], s_3de8d0[], s_3de8d8[];   /* "%02d", "%03d", "%08d" */
extern int g_9bda10;         /* 0x9BDA10 */
/* scene input handler (0x154AB0) */
extern int  pad_checkPauseRequest(int);        /* 0x1745F0 */
extern void side_incContinueCount(unsigned char);  /* 0x1A0870 */
extern void side_setOtherEntryPrompt(unsigned char);  /* 0x1A08B0 */
extern void side_entryPollDoneStub(void);       /* 0x1A0900 */
extern void side_saveEntryStates(void);       /* 0x1A0790 */
extern void pause_open();           /* 0x3054D0 */
extern void menu_resetSelectTimers(void);       /* 0x130800 */

#include "funcs.h"   /* one prototype per function (scripts/funcs.py, docs/PASS-PLAN.md T5); declarations above stay where they are */
