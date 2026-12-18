#include "ssa.h"

Tuple *PpSsaFindDef(Tuple *use, Tuple **definition);

// @ 0x1007eff0 forced 0,1,2,3,4,8,7,5,6
int __fastcall PpSsaDeadStoreWriteToSameMemCanUnkill(Tuple *t)
{
    Tuple *defOut;
    const unsigned magic = 0x529;
    if (t->src) {
        Tuple *def = PpSsaFindDef(t->src, &defOut);
        if (!def || def->opcode == magic)
            return 0;
    }
    if (!t->dst)
        return 1;
    Tuple *def2 = PpSsaFindDef(t->dst, &defOut);
    return def2 && def2->opcode != magic;
}
