#include "symbols.h"
extern void stage_parseObjectTree();
extern void stage_parseSection2();
extern void stage_parseSection3();
extern void stage_parseSection4();
extern void stage_parseSection5();
extern void stage_parseSection6();
extern void stage_parseSection7();
extern void stage_parseSection8();
extern void FUN_00308b70();
extern void stage_initNodeTransforms();
extern void stage_initNodeBaseMatrices();
extern char g_1d347a0[];

/* stage_parseStageData 0x309630, 224 bytes */
/* desc: Runs all stage data section parsers, resolves node references and builds the textures and transform tables. */
void stage_parseStageData(void)
{
    int v;

    stage_clearModelPools();
    stage_resetModelState();
    v = g_1d31e50;
    stage_parseObjectTree(&v);
    stage_parseSection2(&v);
    stage_parseSection3(&v);
    stage_parseSection4(&v);
    stage_parseSection5(&v);
    stage_parseSection6(&v);
    stage_parseSection7(&v);
    stage_parseSection8(&v);
    stage_parseSection9(&v);
    stage_allocTextureBuffers(&v);
    stage_linkObjectRefs();
    stage_resolveObjectAndSection3Nodes();
    stage_resolveSection4Nodes();
    stage_resolveSection5Nodes();
    stage_copyTextureImages();
    stage_resolveSection7Nodes();
    stage_resolveSection8Nodes();
    stage_initTextureDescriptors();
    FUN_00308b70();
    stage_initNodeTransforms(g_1d347a0);
    stage_initNodeBaseMatrices(g_1d347a0);
}
