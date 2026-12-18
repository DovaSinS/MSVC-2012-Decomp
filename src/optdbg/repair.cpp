// CDbgInfoGenerator::RepairIsParam (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

struct Inner { void *field_0; char field_4[0x18]; Tuple *field_1c; };
struct FuncField8 { Inner *field_0; };
struct FuncLayout { char field_0[8]; FuncField8 *field_8; };
struct SymInfo { char field_0[0x34]; unsigned char flag_34; char field_35[0xa]; unsigned char flag_3f; };
struct SymLayout { void *field_0; SymInfo *field_4; };

// @ 0x101dcdf0 exact
void CDbgInfoGenerator::RepairIsParam()
{
    FuncLayout *f = (FuncLayout *)func;
    Tuple *t = Tuple::FindNext(f->field_8->field_0->field_1c, 0x17);
    Tuple *sym = (Tuple *)t->field_2c;
    while (sym) {
        SymLayout *s = (SymLayout *)GetNormalizedSym(sym);
        if (s && s->field_4->flag_34 == 1) {
            unsigned char cl = s->field_4->flag_3f;
            if ((cl & 0xe) == 2)
                s->field_4->flag_3f = (cl & 0xf7) | 6;
        }
        sym = sym->next;
    }
}

}
