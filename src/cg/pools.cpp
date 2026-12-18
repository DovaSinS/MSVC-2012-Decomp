// build: /Ob1 /Oi
#include "cg.h"
#include "pool_items.h"

// @ 0x100ee650 forced 0,1,2,4,3; order 1 1 < 0
template tagCALLGRAPHNODE *MscListNew(int, tagCALLGRAPHNODE **);
// @ 0x10117070 open frame: even with the recycle block split out, the build saves edi around memset instead of at entry
template tagCALLGRAPHEDGE *MscListNew(int, tagCALLGRAPHEDGE **);
// @ 0x10115de0 open frame: edi is saved in the recycle path rather than across both allocation paths
template tagCALLGRAPHCALLSITE *MscListNew(int, tagCALLGRAPHCALLSITE **);

// @ 0x1013ac30 exact
tagCALLGRAPHCALLSITE *CgAddCallSite(tagCALLGRAPHEDGE *edge, tagSYMBOL *sym, unsigned position)
{
    // The pool is fixed in MscListNew, so the linked call leaves edge in ecx.
    tagCALLGRAPHCALLSITE *site = MscListNew((int)edge, &g_103e5f4c);
    site->next = edge->callSites;
    edge->callSites = site;
    site->position = (unsigned short)position;
    if (sym->attributes & 0x8000) {
        unsigned count = sym->callSiteCount + 1;
        if (count)
            sym->callSiteCount = count;
    }
    return site;
}
