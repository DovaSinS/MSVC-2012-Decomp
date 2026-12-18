// IdScopeManager methods from dbg.obj.
#include "dbg.h"

struct TypeScope {
    char field_0[0x50];
    unsigned long firstLocalId;
    tagMOD *importedModule;
};
struct tagMOD {
    char field_0[0x2c8];
    TypeScope *scope;
};

// @ 0x1018bae0 forced 0,5,6,1,2,3,4
bool IdScopeManager::IsIdCrossScope(tagMOD *source, unsigned long id)
{
    if (id < 0x1000 || module == source)
        return false;
    if (id < source->scope->firstLocalId)
        source = source->scope->importedModule;
    // The explicit cast keeps the result in al without clearing all of eax.
    return static_cast<bool>(source != module);
}

// @ 0x101beb00 exact
void IdScopeManager::SetFuncSourceFileLine(tagSYMBOL *sym, unsigned long line1, unsigned long line2)
{
    struct Pair { tagSYMBOL *sym; unsigned long line1; unsigned long line2; } pair = {sym, line1, line2};
    map.sub_101be5b0(&pair);
}
