// Security and MSIL capability checks in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

extern void *CGnodes;
extern tagSYMBOL *symlook(unsigned long, void *mod);
extern tagCALLGRAPHNODE *CgFindNode(tagSYMBOL *sym);

struct CallGraphNode { char field_0[0x14]; void *calls; };

// @ 0x101f6e20 open other: the original has a branch between the symlook and direct-symbol paths
int WvmContainsSecurityCheckedCall(tagFUNC *func)
{
    if (!CGnodes)
        return 0;
    tagSYMBOL *sym = *(tagSYMBOL **)func;
    CallGraphNode *node = (CallGraphNode *)CgFindNode(sym);
    for (void *p = node->calls; p; p = *(void **)p) {
        if (*(unsigned char *)((char *)p + 0xa) & 1)
            p = *(void **)((char *)p + 4);
        else {
            void *callee = *(void **)((char *)p + 4);
            if (!callee)
                continue;
            tagSYMBOL *s = symlook(*(unsigned long *)callee, *(void **)((char *)sym + 8));
            if (*(unsigned char *)((char *)s + 0x34) != 4)
                continue;
            if (!(*(unsigned *)(s + 0x20) & 0x200000))
                continue;
            unsigned flag = (*(unsigned *)((char *)s + 0x3b) >> 15) & 1;
            if (flag) {
                if (!*(int *)((char *)s + 0x9e))
                    continue;
            }
            if (!flag) {
                int r = IMetaHasSecurityCheck((tagCILMETASCOPE *)((char *)s + 8), *(unsigned *)((char *)s + 0x9e));
                if (r)
                    return 1;
            } else {
                int r = IMetaHasSecurityCheck((tagCILMETASCOPE *)((char *)s + 8), *(unsigned *)((char *)s + 0x9e));
                if (r)
                    return 1;
            }
        }
    }
    return 0;
}
