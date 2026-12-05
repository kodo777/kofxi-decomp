#include "symbols.h"
extern int g_9bd3a0;
#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()
typedef struct Ctx {
	char pad0[4];
	char name[0x24];
	int *p28;
	int pad2c;
	int v30;
	char pad34[4];
	unsigned short cnt;
	char pad3a[2];
	int f3c;
	int f40;
	int f44;
	char f48[1];
} Ctx;
typedef struct Obj {
	char pad0[4];
	char name[0x20];
	int *p24;
	int *p28;
	unsigned char t2c;
	char pad2d[3];
	int v30;
	int v34;
	unsigned short v38;
	int *p3c;
	int *p40;
	int v44;
	char v48;
} Obj;
extern int FUN_0011b970();
extern int FUN_0011c658();
extern int FUN_0011c3a8();
extern int FUN_0011c188();
extern int file_findDiscEntry();
extern void FUN_001284a8(char *, ...);
extern int file_decompressLzChunk(int, int, int, char *);
extern void pool_freeBlockCoalesce(int p);
extern void debug_printHeapFree();
void file_LoadFileLoop(int *a0);
void file_LoadFileTask(int *a0);
void file_LoadBcccFileDecodeLoop(int *arg);
void file_LoadBcccFileReadLoop(int *a0);

/* file_LoadFileLoop 0x32C930, 272 bytes */
void file_LoadFileLoop(int *a0)
{
	Obj *o = *(Obj **)((char *)a0 + 16);
	int sp3c, sp38, sp34;
	char sp30[4];

	o->v38 = o->v38 + 1;
	if (FUN_0011b970(1) == 0) {
		if (FUN_0011c658() != 0) {
			FUN_001284a8("%s load error! retry...\n", o->name);
			file_findDiscEntry(o->name, &sp3c, &sp38, &sp34);
			sp30[2] = 0;
			sp30[0] = 30;
			sp30[1] = 1;
			while (FUN_0011c3a8(sp3c, sp34, *(int *)o->p24, sp30) == 0) {
			}
		} else {
			if (o->p28 != 0) {
				*o->p28 = o->v30;
			}
			task_destroy(a0);
			if (g_9bd3a0 != 0) {
				g_9bd3a0 -= 1;
			}
			FUN_001284a8("%s load time: %i\n", o->name, o->v38);
		}
	}
}
/* file_LoadFileTask 0x32CA40, 352 bytes */
void file_LoadFileTask(int *a0)
{
	Obj *o;
	int sp5c, sp58, sp54;
	char sp50[4];
	int sz, blk;

	if (g_9bd3a0 == 0) {
		if (FUN_0011c188(1) != 6) {
			o = *(Obj **)((char *)a0 + 16);
			if (file_findDiscEntry(o->name, &sp5c, &sp58, &sp54) < 0) {
				((Unal *)0)->v = 1;
			}
			o->v30 = sp54;
			o->v34 = 0;
			sz = o->v30 << 11;
			switch (o->t2c) {
			case 0:
				if (*o->p24 != 0) {
					pool_freeBlockCoalesce(*o->p24);
					*o->p24 = 0;
				}
				blk = heap_allocFirstFit64(sz);
				if (blk == 0) {
					return;
				}
				break;
			case 1:
				blk = *o->p24;
				break;
			default:
				break;
			}
			g_9bd3a0 += 1;
			sp50[0] = 30;
			sp50[1] = 1;
			sp50[2] = 0;
			o->v38 = 0;
			*o->p24 = blk;
			while (FUN_0011c3a8(sp5c, sp54, blk, sp50) == 0) {
			}
			scene_change((SceneFn)file_LoadFileLoop, (int)a0);
		}
	}
}
/* file_LoadBcccFileDecodeLoop 0x32CBA0, 176 bytes */
void file_LoadBcccFileDecodeLoop(int *arg)
{
	Ctx *c = (Ctx *)arg[4];
	int r;
	c->cnt++;
	r = file_decompressLzChunk(c->f40, c->f44, 0x40000, c->f48);
	if (r < 0) {
		r = -r;
		c->f40 += 0x40000;
		c->f44 += r;
	} else {
		if (c->p28 != 0) {
			*c->p28 = c->v30;
		}
		FUN_001284a8(s_4045d0, c->name, c->cnt);
		pool_freeBlockCoalesce(c->f3c);
		task_destroy(arg);
	}
}
/* file_LoadBcccFileReadLoop 0x32CC50, 384 bytes */
void file_LoadBcccFileReadLoop(int *a0)
{
	int sp4c, sp48, sp44;
	char sp40[4];
	Obj *o;
	unsigned s0;

	o = *(Obj **)((char *)a0 + 16);
	o->v38 = o->v38 + 1;
	if (FUN_0011b970(1) == 0) {
		if (FUN_0011c658() != 0) {
			file_findDiscEntry(o->name, &sp4c, &sp48, &sp44);
			sp40[0] = 30;
			sp40[1] = 1;
			sp40[2] = 0;
			while (FUN_0011c3a8(sp4c, sp44, o->p3c, sp40) == 0) {
			}
			return;
		}
		if (g_9bd3a0 != 0) {
			g_9bd3a0 -= 1;
		}
		FUN_001284a8("%s load time: %i\n", o->name, o->v38);
		s0 = *o->p3c;
		if ((s0 & 0x7ff) != 0) {
			s0 = (s0 & ~0x7ff) + 0x800;
		}
		switch (o->t2c) {
		case 0:
			*o->p24 = heap_allocFirstFit64(s0);
			break;
		case 1:
			break;
		}
		if (*o->p24 == 0) {
			debug_printHeapFree();
		} else {
			o->p40 = o->p3c;
			o->p40 = o->p40 + 1;
			o->v44 = *o->p24;
			o->v48 = 0;
			o->v30 = s0;
			o->v38 = 0;
			scene_change((SceneFn)file_LoadBcccFileDecodeLoop, (int)a0);
		}
	}
}
