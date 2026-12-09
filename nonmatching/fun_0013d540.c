/* NON-MATCHING best attempt: best 95.9%: local declaration order decides the s-regs: 'int h, g, d, a, o, b, e, c, f, r, gu, hu;' (o assigned after the decls) took 94.6->95.9, obj/g/d/a now right. Left: o s1/h s5 swapped (target o s5, h s1), so e6f0 arg moves are swapped, and stage 3/4 temps (target p a2, t a3, d*5 a0; ours a1/a2/v0). Separate gu/hu vars for the e6c0 results: no change; g computed before h: worse load order. Next: permute decl order of o vs h (e.g. 'int o, g, d, a, h, ...' or h after o), then stage-3 temps */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define com_getHealthRank FUN_0013d780_shared_h
#define com_getHealthCompareRank FUN_0013d7e0_shared_h
#define com_getTimeRank FUN_0013d860_shared_h
#define com_getDifficulty FUN_0013e170_shared_h
#define com_getSkillStep FUN_0013e1a0_shared_h
#define com_getLostMemberCount FUN_0013e6c0_shared_h
#define com_getMatchupLevelBonus FUN_0013e6f0_shared_h
#define com_getCommonParamTable FUN_0018dd20_shared_h
#include "symbols.h"
#undef com_getHealthRank
#undef com_getHealthCompareRank
#undef com_getTimeRank
#undef com_getDifficulty
#undef com_getSkillStep
#undef com_getLostMemberCount
#undef com_getMatchupLevelBonus
#undef com_getCommonParamTable

extern int side_getPointActor(int);
extern int com_getDifficulty(void);
extern int com_getSkillStep(void);
extern int com_getHealthRank(char *);
extern int com_getHealthCompareRank(char *);
extern int com_getTimeRank(void);
extern unsigned char com_getLostMemberCount(int);
extern unsigned char com_getMatchupLevelBonus(char *, int);
extern int com_getCommonParamTable(int idx);
extern unsigned char g_415c78;
extern unsigned char g_415c80;
extern unsigned char g_415c88;
extern unsigned char g_415c90;
extern unsigned char g_415c98;
extern unsigned char g_415ca0;

int com_calcAiLevel(char *obj)
{
    int h, g, d, a, o, b, e, c, f, r, gu, hu;
    unsigned char t;
    signed char *q;
    unsigned char *p;
    int sum;
    o = side_getPointActor(*(int *)(obj + 0xdc));
    if (o == 0) return 0;
    h = (*(unsigned int *)(o + 0xdc) & 0xc) >> 2;
    g = (*(unsigned int *)(obj + 0xdc) & 0xc) >> 2;
    a = com_getDifficulty();
    b = com_getSkillStep();
    c = com_getHealthRank(obj);
    d = com_getHealthCompareRank(obj);
    e = com_getTimeRank();
    gu = com_getLostMemberCount(g);
    hu = com_getLostMemberCount(h);
    f = com_getMatchupLevelBonus(obj, o);
    sum = 0;
    r = com_getCommonParamTable(0);
    if (r == 0) return 0;
    p = (unsigned char *)(r + (a + b * 8));
    g_415c78 = *p;
    sum += *p;
    r = com_getCommonParamTable(1);
    if (r == 0) return 0;
    p = (unsigned char *)(r + a);
    g_415c80 = *p;
    sum += *p;
    r = com_getCommonParamTable(2);
    if (r == 0) return 0;
    p = (unsigned char *)(r + e);
    q = (signed char *)p + d * 5;
    t = *p;
    g_415c88 = t;
    sum += *p;
    g_415c88 = t + *q;
    sum += (unsigned char)*q;
    r = com_getCommonParamTable(3);
    if (r == 0) return 0;
    p = (unsigned char *)(r + c);
    q = (signed char *)p + d * 4;
    t = *p;
    g_415c90 = t;
    sum += *p;
    g_415c90 = t + *q;
    sum += (unsigned char)*q;
    r = com_getCommonParamTable(4);
    if (r == 0) return 0;
    p = (unsigned char *)(r + (gu + (hu * 3)));
    g_415c98 = *p;
    sum += *p;
    sum += f;
    g_415ca0 = f;
    if (sum >= 16) sum = 15;
    return sum;
}
