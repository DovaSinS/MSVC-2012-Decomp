// DebugSOptimizedCodeSymbols::db_entry (optdbg.obj).
#include "fleet/optdbg_s038.h"

void __fastcall freemem(tagMEMPOOL pool);

namespace DebugInfoClasses {

// @ 0x101dd490 exact
void DebugSOptimizedCodeSymbols::db_entry(tagFUNC *func)
{
    OptDbg::CDbgInfoGenerator *gen = Allocate<8, OptDbg::CDbgInfoGenerator,
        tagFUNC *&, DebugInfoClasses::DebugSOptimizedCodeSymbols *const>(func, this);
    gen->GenerateProcSym();
    gen->EmitDebugInfo();
    freemem((tagMEMPOOL)9);
    freemem((tagMEMPOOL)8);
    DebugSSymbols::db_entry(func, false);
}

}
