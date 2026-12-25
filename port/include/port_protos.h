/* Prototypes the port build needs where the game C leaves a call implicit (the CodeWarrior build calls without one; adding
   them to matched units could change their code). Each is copied from the function's definition and given only to the units
   that call it implicitly (port/Makefile defines PORT_UNIT_<unit>): other units declare some of these differently. Unprototyped
   (only the return type matters; none takes a float, which an implicit call would pass as double). The port
   build makes an implicit declaration an error, so a new one fails the build and goes here. */
#ifndef PORT_PROTOS_H
#define PORT_PROTOS_H
#if defined(PORT_UNIT_fun_00329960)
void gfx_setPaletteBankStub();   /* defined in src/fun_0019f310.c (void) */
#endif
#if defined(PORT_UNIT_fun_00184840)
void array_setS16();   /* defined in src/fun_0012efa0.c (short *arr, int idx, short val) */
#endif
#if defined(PORT_UNIT_fun_0015f340)
int callQueueA_clear();   /* defined in src/fun_0015eee0.c (void) */
#endif
#if defined(PORT_UNIT_fun_00327240)
char * director_getCtrlSlot();   /* defined in src/fun_00321f70.c (int a, int b) */
#endif
#if defined(PORT_UNIT_fun_00190f30) || defined(PORT_UNIT_fun_001902f0)
int director_isCtrlDone();   /* defined in src/fun_00323b40.c (int a, int b) */
#endif
#if defined(PORT_UNIT_fun_0032c3e0)
void director_setCtrlOffset();   /* defined in src/fun_00323820.c (int a0, short a1, short a2, int a3) */
#endif
#if defined(PORT_UNIT_fun_00329960)
void gfx_bindTextureStub();   /* defined in src/fun_0019f340.c (void) */
#endif
#if defined(PORT_UNIT_fun_0015cde0)
void gfx_selectQuadSide();   /* defined in src/fun_0015ca80.c (unsigned char mode, unsigned char *out, float *p) */
#endif
#if defined(PORT_UNIT_fun_003571f0)
void obj_dispatchFlagHandlers();   /* defined in src/fun_001847b0.c (int *obj, unsigned flags) */
#endif
#if defined(PORT_UNIT_fun_002fdba0)
unsigned short pad_readButtons();   /* defined in nonmatching/fun_001a3420.c (int a, int b, int c) */
#endif
#if defined(PORT_UNIT_fun_00153870) || defined(PORT_UNIT_fun_0019c130) || defined(PORT_UNIT_fun_00312930)
void pool_freeBlockCoalesce();   /* defined in src/fun_001a4db0.c (int key) */
#endif
#if defined(PORT_UNIT_fun_002fd4a0)
void save_computeChecksums();   /* defined in src/fun_002fd2c0.c (unsigned char *p) */
#endif
#if defined(PORT_UNIT_fun_002fd760)
int save_verifyChecksums();   /* defined in src/fun_002fd3a0.c (unsigned char *p) */
#endif
#if defined(PORT_UNIT_fun_0015dbf0)
void scene_gotoNext();   /* defined in src/fun_00155dc0.c (int *p) */
#endif
#if defined(PORT_UNIT_fun_00131480) || defined(PORT_UNIT_fun_001369a0)
void side_resetByMode();   /* defined in src/fun_001a0c00.c (void) */
#endif
#endif
