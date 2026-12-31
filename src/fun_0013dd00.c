#include "symbols.h"

extern char *side_getPointActor(int p);
extern char *com_getCharRangeList(int a0, unsigned short a1, unsigned char a2, unsigned char a3);

/* com_isTargetInHeightRange 0x13DD00, 304 bytes */
/* desc: Tests whether the opponent's vertical position lies inside the matchup table's height window for the current situation. */
/* permclean: removed the new_var alias, the unreachable o += 0, the duplicate return 0, the unused v and the reuse of a1/a2 for two meanings; kept: charId and animScriptSet as locals (read inside the call, the loads are scheduled differently, 94.7%) */
int com_isTargetInHeightRange(char *o)
{
  char *target;
  char *range;
  int situation;
  int charId;
  int animScriptSet;
  int lower;
  int upper;

  target = side_getPointActor(*(int *)(o + 0xdc));
  if (target == 0)
  {
    return 0;
  }
  situation = com_getSituationIndex(o);
  charId = *(unsigned short *)(o + 0xea);
  animScriptSet = *(unsigned char *)(o + 0xf7);
  range = com_getCharRangeList(*(int *)(o + 0xdc), charId, animScriptSet, 0);
  if (range == 0)
  {
    return 0;
  }
  range = range + *(unsigned short *)(target + 0xea) * 0x48 + situation * 6;
  lower = *(unsigned char *)(range + 4) * 2;
  upper = *(unsigned char *)(range + 5) * 2;
  if (lower == 0 && upper == 0)
  {
    return 1;
  }
  if (situation < 6)
  {
    if (*(short *)(target + 2) <= g_stage.marginBottom - lower && *(short *)(target + 2) >= g_stage.marginBottom - upper)
    {
      return 1;
    }
  }
  else if (*(short *)(target + 2) <= *(short *)(o + 2) + lower && *(short *)(target + 2) >= *(short *)(o + 2) - upper)
  {
    return 1;
  }
  return 0;
}
