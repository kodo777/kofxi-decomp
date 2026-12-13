#include "symbols.h"
#include "port.h"
typedef struct Item307a00 {
    char pad[0x20];
    char name[1];
} Item307a00;
typedef struct Node307a00 {
    int f0;
    struct Node307a00 *next;
    Item307a00 *item;
} Node307a00;
extern int g_1d347a0;
/* 0x1D347A0 */
extern char g_nodes307c60[];
/* 0x1D37890 */
/* 0x1D347BC */
/* 0x1D347C0 */
/* 0x1D34CC0 */
#pragma pack(1)
typedef struct { char pad; int v; } Unal307c60;
#pragma pack()
typedef struct N307c60 { struct N307c60 *f0; struct N307c60 *f4; struct N307c60 *f8; struct N307c60 *fc; unsigned char *data; char pad[0xac]; } N307c60;
typedef struct R307c60 {
    unsigned char type; char p0[0x10f];
    unsigned int f110, f114, f118, f11c, f120, f124, f128;
    char p1[0x14];
    unsigned int f140[3];
    char p4[4];
    unsigned int f150;
    char p2[4];
    unsigned int f158;
    char p3[0x24];
    unsigned int f180, f184;
} R307c60;
/* 0x1D378A0 */
extern unsigned int g_1d21e00;
/* 0x1D21E00 */
extern unsigned int g_1d21e20;
/* 0x1D21E20 */
extern ListNode g_1d34cc0[];
extern char g_1d339a0[];
/* 0x1D339A0 */
#pragma pack(1)
typedef struct { char pad; int v; } Unal308480;
#pragma pack()
typedef struct N308480 { struct N308480 *prev; struct N308480 *next; unsigned char *data; int pad; } N308480;
extern N308480 *g_headB;
extern N308480 g_poolB[32];
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
typedef struct Node308670 {
    int f0;
    struct Node308670 *next;
    int data;
} Node308670;
extern char g_nodes2_307c60[];
typedef struct Tree308730 {
    int f0;
    struct Tree308730 *right;
    struct Tree308730 *left;
    int fc;
    char *name;
} Tree308730;
int FUN_00129e28(char *a, char *b);
Item307a00 *stage_findChildByName(char *self, char *key, int n);
void stage_clearModelPools(void);
void stage_resetModelState(void);
void stage_parseObjectTree(unsigned char **arg0);
void stage_parseSection2(unsigned char **arg0);
void stage_parseSection3(unsigned char **arg0);
void stage_parseSection4(unsigned char **arg0);
void stage_parseSection5(unsigned char **arg0);
void stage_parseSection6(unsigned char **arg0);
void stage_parseSection7(unsigned char **arg0);
void stage_parseSection8(unsigned char **arg0);
void stage_allocTextureBuffers(int *p);
int stage_findSiblingData(char *self, char *key);
void stage_linkObjectRefs(void);
Tree308730 *stage_findNodeInTree();
Tree308730 *stage_findNode(int *p, char *key);

/* stage_findChildByName 0x307A00, 144 bytes */
/* desc: Returns the n-th entry with a matching name in the list at offset 8 of a stage data node. */
Item307a00 *stage_findChildByName(char *self, char *key, int n)
{
    Node307a00 *node;
    for (node = *(Node307a00 **)(self + 8); node != 0; node = node->next) {
        if (FUN_00129e28(node->item->name, key) == 0) {
            if (n != 0) {
                n--;
            } else {
                return node->item;
            }
        }
    }
    return 0;
}
/* stage_clearModelPools 0x307A90, 256 bytes */
/* desc: Zeroes the model list heads and clears the node and record pools before stage data is parsed. */
void stage_clearModelPools(void)
{
    g_1d347a0 = 0;
    g_nodeHead = 0;
    g_1d347a8 = 0;
    g_listHead2 = 0;
    g_listHead = 0;
    g_1d347b4 = 0;
    g_1d347b8 = 0;
    g_headB = 0;
    FUN_001272d8(g_nodes307c60, 0, 0x16080);
    FUN_001272d8(g_nodePool, 0, 0x1608);
    FUN_001272d8(g_recNodes, 0, 0x8E8);
    FUN_001272d8(g_listPool2, 0, 0x7D0);
    FUN_001272d8(g_listPool, 0, 0x280);
    FUN_001272d8(g_1d34cc0, 0, 0x280);
    FUN_001272d8(g_recNodesB, 0, 0x300);
    FUN_001272d8(g_poolB, 0, 0x200);
}
/* stage_resetModelState 0x307B90, 208 bytes */
/* desc: Clears the stage model section globals and initialises its matrix. */
void stage_resetModelState(void)
{
    float v[4];

    g_1d34790 = 0;
    g_1d34788 = -1;
    g_1d34780 = -1;
    g_1d34748 = 0;
    g_1d34740 = -1;
    g_1d34738 = -1;
    g_1d34778 = 0;
    g_1d34770 = 0;
    g_1d34768 = 0;
    g_1d34760 = 0;
    g_1d34758 = 0;
    g_1d34750 = 0;
    g_1d34730 = 0;
    g_1d34728 = 0;
    g_1d34720 = 0;
    FUN_00103cc0(g_1d31e70);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    v[3] = 1.0f;
    FUN_00103a48(g_1d31e70, g_1d31e70, v);
}
/* stage_parseObjectTree 0x307C60, 704 bytes */
/* desc: Builds the object node tree from the stage file hierarchy bytes and fixes up each object record's offsets. */
void stage_parseObjectTree(unsigned char **arg0)
{
    N307c60 *cur = (N307c60 *)g_nodes307c60;
    unsigned char *p = *arg0;
    unsigned int n = 1;
    unsigned int i;
    N307c60 *t;
    R307c60 *r;

    if (*p != 0xFF) {
        g_1d347a0 = (int)cur;
    }
    while (*p != 0xFF) {
        if (*p == 1) {
            t = &((N307c60 *)g_nodes307c60)[n++];
            cur->f8 = t;
            t->fc = cur;
            cur = cur->f8;
        }
        if (*p == 2) {
            t = &((N307c60 *)g_nodes307c60)[n++];
            cur->f4 = t;
            t->f0 = cur;
            t->fc = cur->fc;
            cur = cur->f4;
        }
        if (*p == 0) {
            t = cur->f0;
            if (t != 0) {
                cur = t;
            } else {
                t = cur->fc;
                if (t != 0) {
                    cur = t;
                }
            }
        }
        p++;
    }
    ((N307c60 *)g_nodes2_307c60)[n].f0 = 0;
    p++;
    while ((unsigned int)p & 0xF) {
        p++;
    }
    if (n >= 470) {
        ((Unal307c60 *)0)->v = 1;
    }
    g_1d21e00 = n;
    g_1d21e20 = 0;
    if (*p != 0) {
        N307c60 *q = (N307c60 *)g_nodes307c60;
        do {
            r = (R307c60 *)p;
            q->data = p;
            q++;
#define FIX(x) if (x) x = (unsigned int)(p + x)
            FIX(r->f114);
            FIX(r->f118);
            FIX(r->f120);
            FIX(r->f124);
            FIX(r->f128);
            for (i = 0; i < 3; i++) {
                FIX(r->f140[i]);
            }
            FIX(r->f150);
            FIX(r->f158);
            FIX(r->f180);
            if (r->f110 > 0x1000) {
                ((Unal307c60 *)0)->v = 1;
            }
            g_1d21e20 = g_1d21e20 + r->f11c;
            p += r->f184;
        } while (*p != 0);
    }
    *arg0 = p + 4;
}
/* stage_parseSection2 0x307F20, 160 bytes */
/* desc: Links the second stage file section's 100-byte records into a list. */
void stage_parseSection2(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    Node307 *cur PORT_UNINIT(0);   /* read uninitialized only if the loop runs after an empty first entry: it cannot */

    if (*p != 0) {
        cur = g_nodePool;
        g_nodeHead = cur;
        g_nodePool[0].data = p;
        p += 100;
    }
    while (*p != 0) {
        cur->next = &g_nodePool[n + 1];
        g_nodePool[n + 1].prev = cur;
        cur = cur->next;
        cur->data = p;
        p += 100;
        n++;
    }
    if (n >= 470) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
/* stage_parseSection3 0x307FC0, 224 bytes */
/* desc: Links the third stage file section's variable-size records into a list and fixes up their offsets. */
void stage_parseSection3(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    RecNode *cur;

    if (*p != 0) {
        cur = g_recNodes;
        g_1d347a8 = cur;
        g_1d35998 = p;
        *(int *)(p + 0x50) = (int)(p + *(int *)(p + 0x50));
        p += *(int *)(g_1d35998 + 0x4c) * 8 + 0x54;
    }
    while (*p != 0) {
        cur->next = &g_recNodes[n + 1];
        g_recNodes[n + 1].prev = cur;
        n++;
        cur = cur->next;
        cur->next = 0;
        cur->rec = p;
        *(int *)(p + 0x50) = (int)(p + *(int *)(p + 0x50));
        p += *(int *)(cur->rec + 0x4c) * 8 + 0x54;
    }
    if (n >= 190) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
/* stage_parseSection4 0x3080A0, 288 bytes */
/* desc: Links the fourth stage file section's variable-size records into a list and fixes up their offsets. */
void stage_parseSection4(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    ListNode *cur;

    while ((unsigned int)p & 0xf) {
        p++;
    }
    if (*p != 0) {
        cur = g_listPool2;
        g_listHead2 = cur;
        g_listPool2[0].data = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        p += *(int *)(g_listPool2[0].data + 0x24) * 0x60 + 0x30;
    }
    while (*p != 0) {
        cur->next = &g_listPool2[n + 1];
        g_listPool2[n + 1].prev = cur;
        n++;
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        p += *(int *)(cur->data + 0x24) * 0x60 + 0x30;
    }
    if (n >= 100) {
        *(int *)1 = 1;
    }
    *arg0 = p + 4;
}
/* stage_parseSection5 0x3081C0, 176 bytes */
/* desc: Links the fifth stage file section's 60-byte records into a list. */
void stage_parseSection5(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    ListNode *cur PORT_UNINIT(0);   /* read uninitialized only if the loop runs after an empty first entry: it cannot */

    if (*p != 0) {
        cur = g_listPool;
        g_listHead = cur;
        g_listPool[0].data = p;
        p += 60;
    }
    while (*p != 0) {
        cur->next = &g_listPool[n + 1];
        g_listPool[n + 1].prev = cur;
        if (++n >= 32) {
            *(int *)1 = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        p += 60;
    }
    *arg0 = p + 4;
}
/* stage_parseSection6 0x308270, 304 bytes */
/* desc: Parses the sixth stage data section, linking its 0x10010-byte blocks into a list; sits between the section 5 and section 7
 * parsers. */
void stage_parseSection6(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    ListNode *cur;

    FUN_001272d8(g_1d339a0, 0, 0x80);
    while ((unsigned int)p & 0xF) {
        p++;
    }
    if (*p != 0) {
        cur = g_1d34cc0;
        g_1d347b4 = (N308a20 *)cur;
        g_1d34cc0[0].data = p;
        g_1d34cc0[0].pad[1] = 0;
        p += 0x10010;
    }
    while (*p != 0) {
        cur->next = &g_1d34cc0[n + 1];
        g_1d34cc0[n + 1].prev = cur;
        if (++n >= 32) {
            *(int *)1 = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        cur->pad[1] = n;
        p += 0x10010;
    }
    *arg0 = p + 4;
}
/* stage_parseSection7 0x3083A0, 224 bytes */
/* desc: Links the seventh stage file section's variable-size records into a list and fixes up their offsets. */
void stage_parseSection7(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    RecNode *cur;

    if (*p != 0) {
        cur = g_recNodesB;
        g_1d347b8 = cur;
        g_recNodesB[0].rec = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        *(int *)(p + 0x30) = (int)(p + *(int *)(p + 0x30));
        p += *(int *)(p + 0x34);
    }
    while (*p != 0) {
        cur->next = &g_recNodesB[n + 1];
        g_recNodesB[n + 1].prev = cur;
        n++;
        if (n >= 64) {
            *(int *)1 = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->rec = p;
        *(int *)(p + 0x2c) = (int)(p + *(int *)(p + 0x2c));
        *(int *)(p + 0x30) = (int)(p + *(int *)(p + 0x30));
        p += *(int *)(p + 0x34);
    }
    *arg0 = p + 4;
}
/* stage_parseSection8 0x308480, 160 bytes */
/* desc: Links the eighth stage file section's 44-byte records into a list. */
void stage_parseSection8(unsigned char **arg0)
{
    unsigned char *p = *arg0;
    unsigned int n = 0;
    N308480 *cur PORT_UNINIT(0);   /* read uninitialized only if the loop runs after an empty first entry: it cannot */

    if (*p != 0) {
        cur = g_poolB;
        g_headB = cur;
        g_poolB[0].data = p;
        p += 44;
    }
    while (*p != 0) {
        cur->next = &g_poolB[n + 1];
        g_poolB[n + 1].prev = cur;
        n++;
        if (n >= 32) {
            ((Unal308480 *)0)->v = 1;
        }
        cur = cur->next;
        cur->next = 0;
        cur->data = p;
        p += 44;
    }
    *arg0 = p + 4;
}
/* stage_allocTextureBuffers 0x308520, 336 bytes */
/* 98.8%: hoisting `i = 0;` above t's setup (for (; i < 32; i++)) fixed loop 1 entirely.
 * Loop 2 now has the right schedule but a register permutation: target t=t1,q=t0,i=a3;
 * ours t=t0,q=a3,i=t1. for (i = 0;...) in loop 2 restores regs but loses the schedule (96.5%);
 * i = 0 between t and q: no change. Next: separate counter j for loop 2, or permuter. */
/* desc: Assigns palette and image buffer addresses to the 32 texture slots according to their 4 or 8 bit type. */
void stage_allocTextureBuffers(int *p)
{
  unsigned i;
  int a = *p;
  unsigned char *t;
  int *q;
  int *r;
  while (a & 0xf)
  {
    if (t || q)
    {
      a++;
    }
    else
    {
      a++;
    }
  }

  *(int *)&g_1d33ba0 = a;
  i = 0;
  t = (unsigned char *) ((long) a);
  a += 32;
  q = g_1d33aa0;
  r = g_1d33a20;
  for (; i < 32; i++)
  {
    if (*t)
    {
      *q = a;
      if ((*t) == 8)
      {
        a += 0x400;
      }
      else
      {
        a += 0x40;
      }
      *r = a;
      if ((*t) == 8)
      {
        a += 0x400;
      }
      else
      {
        a += 0x40;
      }
    }
    else
    {
      *q = 0;
    }
    t++;
    q++;
    r++;
  }

  i = 0;
  t = (unsigned char *) ((long) *(int *)&g_1d33ba0);
  q = g_1d33b20;
  for (; i < 32; i++)
  {
    if (*t)
    {
      *q = a;
      if ((*t) == 8)
      {
        a += 0x10000;
      }
      else
      {
        a += 0x8000;
      }
    }
    else
    {
      *q = 0;
    }
    t++;
    q++;
  }

  *p = a;
}
/* fun_00308670 0x308670, 96 bytes */
/* desc: Searches the list at offset 4 for the name at key+0x15c and returns the matching data. */
int stage_findSiblingData(char *self, char *key)
{
    Node308670 *n;
    for (n = *(Node308670 **)(self + 4); n != 0; n = n->next) {
        if (FUN_00129e28((char *)n->data, key + 0x15c) == 0) {
            return n->data;
        }
    }
    return 0;
}
/* fun_003086d0 0x3086D0, 96 bytes */
/* desc: For every object record, resolves its referenced name and stores the result at offset 0x17c. */
void stage_linkObjectRefs(void)
{
    char *p;
    char *key;
    p = g_nodes307c60;
    key = *(char **)g_nodes2_307c60;
    while (key != 0) {
        *(int *)(*(char **)(p + 0x10) + 0x17c) = stage_findSiblingData((char *)&g_1d347a0, key);
        p += 0xc0;
        key = *(char **)(p + 0x10);
    }
}
/* stage_findNodeInTree 0x308730, 144 bytes */
/* desc: Recursively searches the node tree for a node with the given name. */
Tree308730 *stage_findNodeInTree(node, key)
Tree308730 *node;
char *key;
{
    Tree308730 *r;
    if (FUN_00129e28(node->name, key) == 0) {
        return node;
    }
    if (node->left != 0) {
        r = stage_findNodeInTree(node->left, key);
        if (r != 0) return r;
    }
    if (node->right != 0) {
        r = stage_findNodeInTree(node->right, key);
        if (r != 0) return r;
    }
    return 0;
}
/* stage_findNode 0x3087C0, 16 bytes */
/* desc: Searches the node tree from the root held at the given pointer. */
Tree308730 *stage_findNode(int *p, char *key)
{
    return stage_findNodeInTree(*p, key);
}
