// MSIL load symbol: turn a symbol operand into a register load.
#include "fleet/tuple_s026.h"

struct SymRef {
    TupleType *typePtr;        // +0
    char pad4[6];              // +4
    unsigned char gcFlags;     // +0xa
    char pad_b[1];             // +0xb
    void *classList;           // +0xc
};

struct ClassEntry {
    char pad[4];
    void *classInfo;           // +4
};

struct SymbolClass {
    char pad[0x3b];
    unsigned char cls;         // +0x3b
};

// @ 0x101fee20 open type: the symbol/GC-flag access chain at [field_24] is not reconstructed with the original member layout
Tuple * __fastcall MSILLoadSym(Tuple *first, Tuple *second, Tuple *where)
{
    Tuple *secondLocal = second;
    Tuple::ChangeToExtract(secondLocal);
    SymRef *ref = (SymRef *)secondLocal->field_24;
    secondLocal->type = *ref->typePtr;
    ClassEntry *entry = (ClassEntry *)ref->classList;
    if ((((SymbolClass *)entry->classInfo)->cls & 0x1f) == 0xc) {
        secondLocal->set_isGcPtrRef(1);
        ref->gcFlags |= 0x40;
    }
    if ((secondLocal->type.bits & 0xfff) < 4) {
        TyBaseType base = (TyBaseType)secondLocal->type.BaseType();
        if (base != TY_I4 && base != TY_I2) {
            TupleType ty;
            ty.Init(base, 4, TY_ALIGN_DEFAULT);
            Tuple *converted = RdrAddCvts(&secondLocal, ty, &secondLocal);
            Tuple *result = Tuple::Copy(converted, MEMPOOL_DEFAULT);
            result->prev = first;
            return result;
        }
    }
    Tuple *result = Tuple::Copy(secondLocal, MEMPOOL_DEFAULT);
    result->prev = first;
    return result;
}
