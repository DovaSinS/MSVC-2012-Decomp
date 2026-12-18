// Intrinsic tuple constructors and helpers.
#include "fleet/tuple_s045.h"

// @ 0x101e7800 open type: the original mangles the by-value TupleType parameter as GVTupleType@@ (a volatile class by value, the code of VC 2005/2008). cl 17.00.61030 discards top-level cv on a by-value class parameter, so all cv forms tested mangle as VTupleType@@ and this definition cannot be given the public name. It is named by its address instead and kept as a stub that returns the InsertBefore tuple.
Tuple * __fastcall sub_101e7800(volatile TupleType t, Tuple *ins, Tuple *a, Tuple *b, Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *d)
{
    (void)t; (void)a; (void)b; (void)c; (void)fn; (void)d;
    return ins;
}
