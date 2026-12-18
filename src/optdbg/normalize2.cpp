#include "fleet/optdbg_s039.h"

namespace OptDbg {

// (also written as 0x101dccc0 in src/optdbg/generator.cpp, open there; that one counts)
tagSYM *__fastcall CDbgInfoGenerator::GetNormalizedSym(Tuple *tuple)
{
    unsigned int mask = 2u << tuple->kind;
    if ((mask & 0x1e) == 0)
        return 0;
    return GetNormalizedSym((tagSYM *)tuple->field_24);
}

} // namespace OptDbg
