#include "fleet/optdbg_s039.h"

struct tagFUNC {
    char pad[0x74];
    tagSYM *field_74;
    tagSYM *field_78;
};

namespace OptDbg {

// @ 0x101dcb20 open
// schedule: branch polarity and block order differ from the original
tagSYM *__fastcall CDbgInfoGenerator::GetBaseRegister(::tagFUNC *func, tagSYM *sym)
{
    sym = (tagSYM *)sym->field_4;
    if (sym->field_34 == 1) {
        if ((sym->field_3f & 0xe) != 6 && !(sym->field_42 & 0x80))
            return func->field_74;
        return func->field_78;
    }
    return func->field_74;
}

} // namespace OptDbg
