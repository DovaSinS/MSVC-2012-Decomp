// IdScopeManager methods from dbg.obj.
#include "dbg.h"

// @ 0x101beb00 exact
void IdScopeManager::SetFuncSourceFileLine(tagSYMBOL *sym, unsigned long line1, unsigned long line2)
{
    struct Pair { tagSYMBOL *sym; unsigned long line1; unsigned long line2; } pair = {sym, line1, line2};
    map.sub_101be5b0(&pair);
}
