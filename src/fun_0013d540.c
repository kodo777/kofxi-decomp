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
  int h;
  int g;
  int d;
  int a;
  int b;
  int e;
  int c;
  int f;
  int r;
  int gu;
  int hu;
  int o;
  int new_var;
  unsigned char t;
  signed char *q;
  unsigned char *p;
  int sum;
  o = side_getPointActor(*((int *) (obj + 0xdc)));
  if (o == 0)
  {
    return 0;
  }
  new_var = ((*((unsigned int *) (o + 0xdc))) & 0xc) >> 2;
  h = new_var;
  g = ((*((unsigned int *) (obj + 0xdc))) & 0xc) >> 2;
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
  if (r == 0)
  {
    return 0;
  }
  p = (unsigned char *) (r + (a + (b * 8)));
  g_415c78 = *p;
  sum += *p;
  r = com_getCommonParamTable(1);
  if (r == 0)
  {
    return 0;
  }
  p = (unsigned char *) (r + a);
  g_415c80 = *p;
  sum += *p;
  r = com_getCommonParamTable(2);
  if (r == 0)
  {
    return 0;
  }
  p = (unsigned char *) (r + e);
  t = *p;
  g_415c88 = t;
  sum += *p;
  g_415c88 = t + ((signed char *) p)[d * 5];
  sum += p[d * 5];
  r = com_getCommonParamTable(3);
  if (r == 0)
  {
    return 0;
  }
  p = (unsigned char *) (r + c);
  t = *p;
  g_415c90 = t;
  sum += *p;
  g_415c90 = t + ((signed char *) p)[d * 4];
  sum += p[d * 4];
  r = com_getCommonParamTable(4);
  if (r == 0)
  {
    return 0;
  }
  p = (unsigned char *) (r + (gu + (hu * 3)));
  g_415c98 = *p;
  sum += *p;
  sum += f;
  g_415ca0 = f;
  if (sum >= 16)
  {
    sum = 15;
  }
  return sum;
}
