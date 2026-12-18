// LocBlk handling (optdbg.obj).
#include "fleet/optdbg_s038.h"
#include <vector>

namespace OptDbg {

typedef std::vector<tagSYM *, UTCPoolAllocator<8, tagSYM *> > SymVector;

// @ 0x101dcd70 open regalloc: the original keeps blk in edx, s2 in edi and list in esi and uses a single compare-and-save loop; this build spills this into ebx and turns the loop into a test against zero with a rotated pair of checks
void CDbgInfoGenerator::MergeSymList(tagLOCBLK *blk, CDbgInfoGenerator::LocBlkList *list)
{
    tagLOCBLK *s2 = blk->next;
    if (!s2) return;
    tagLOCBLK *p = list->head->next;
    if (!p) {
        list->head = blk;
        return;
    }
    while (p->sym && ((tagLOCBLK *)p->sym)->sym)
        p = (tagLOCBLK *)p->sym;
    p->sym = (tagSYM *)s2;
    ((SymVector *)((char *)this + 0x18))->push_back((tagSYM *)p);
}

} // OptDbg
