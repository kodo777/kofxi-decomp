/* NON-MATCHING best attempt: best 94.8% (unchanged): rule analysis: target issues the table load *q after the p[0x25b] reload but before the |= store, i.e. ordered after the reload yet not after the 2nd sb. Ours: with |= first in source the load is held behind the 2nd sb (q may alias p -> memory dependence, not a rule tie); with n+=*q (or v=p[0x25b]; w=*q; p[0x25b]=v|c; n+=w) before |= the table load wins over the reload despite source order (rule 2/3: it beats the reload by height/uncovered successors), 94.1/94.0. const tables (load free of the store) also put the table load first (94.0). So the difference breaks the alias part: target has the load independent of the 2nd store but scheduled after the reload; untried: volatile on the tables or on p's byte (volatile accesses keep order), table load kept behind the reload via a data dependence, opt_common_subs off / no_branch_likely pragmas */
#include "symbols.h"

/* com_pickClassScript 0x13D8C0, 352 bytes */
unsigned char com_pickClassScript(unsigned char *p, int n)
{
    int k;
    int m;
    int t;
    unsigned char *q;
    if (!(*(int *)(p + 0x490) & 0x2000)) {
        k = 0;
    } else if (*(int *)(p + 0x1c) < 0) {
        k = 2;
    } else {
        k = 1;
    }
    switch (k) {
    case 0:
        t = com_rollGroundScriptClass();
        t += g_415c68;
        if (t < 0) t = 0;
        if (t >= 8) t = 7;
        p[0x25b] = t;
        m = 4;
        n += g_3dc750[t];
        break;
    case 1:
        t = com_rollAirScriptClass();
        q = &g_3dc758[t];
        p[0x25b] = t;
        m = 2;
        p[0x25b] |= 0x40;
        n += *q;
        break;
    case 2:
        t = com_rollAirScriptClass();
        q = &g_3dc760[t];
        p[0x25b] = t;
        m = 2;
        p[0x25b] |= 0x80;
        n += *q;
        break;
    }
    return *(unsigned char *)(n + (int)((float)m * rand_unitFloat()));
}
