// Turning a leaf into an extract.
#include "fleet/tuple_s045.h"

// @ 0x101e7420 open other: the original starts with a frame (push ebp / mov ebp,esp / push ecx / push ecx) and keeps the leaf in esi through HoistLeaf; this compiler strips the frame and uses different registers, and orders the MakeIndir stack arguments differently. No /O or ltcg setting changed it.
Tuple * __fastcall Tuple::ExtractLeaf(Tuple *t, TupleType type, unsigned imm, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra)
{
    (void)imm;
    unsigned char k = t->kind;
    if (k == 3 || k == 5 || ((1u << k) & 6) != 0) {
        ChangeToExtract(t);
        return ChangeLeafType(t, type);
    }
    Tuple *hoisted = HoistLeaf(t, fn, extra);
    tagSYM *sym = (tagSYM *)hoisted->field_24;
    return MakeIndir(0x4fe, type, sym, 0, extra, 0, 0);
}
