// PointsToAnalysis: address-of propagation and preprocessing passes.
#include "p2dpc.h"

// @ 0x10237ac0 open other: needs SymWalkFunction/GetSymHLSLArraySize and exact helpers
void PointsToAnalysis::WalkSrcs(tagSYM *, Tuple *, int, int) {}

// @ 0x1022acc0 open other: needs the array allocations and the AddressOfPhase1 calls
void PointsToAnalysis::AddressOfPropagation() {}

// @ 0x1022afd0 open other: needs the thread-local state and symbol-table walk
void PointsToAnalysis::AddressOfPropagationPhase1() {}

// @ 0x10235be0 open type: the nested TAddrOf* parameter's tag cannot be reproduced by a C++ declaration
void PointsToAnalysis::ProcessInstrForAddrOfPropagation(Tuple *, TAddrOf *) {}
// Publish the address as well: the decorated name above differs in the TAddrOf tag from the original.
void sub_10235be0() {}

// @ 0x102368b0 open other: needs FindDefSym and the exact opcode constants
void PointsToAnalysis::ReplaceMemsetMemcpy(Tuple *) {}

// @ 0x102356d0 open other: needs the thread-local list walk and symbol flag updates
void PointsToAnalysis::Preprocess() {}

// @ 0x1022b360 open other: very large pass, needs the whole symbol analysis
void PointsToAnalysis::Analyze() {}
// build: /O2
// Points-to analysis helpers.
#include <cstdarg>
#include "../include/tuple.h"
extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char *, unsigned int, const char *, ...);

// @ 0x10229470 exact
int __cdecl sub_10229470(char (&buf)[0x40], const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int r = vsprintf_s(buf, 0x40, fmt, args);
    va_end(args);
    return r;
}

struct tagSYM {
    char pad[0x18];
    int field_18;
    char pad2[0x20];
    unsigned int field_3c;
    int field_40;
    int field_44;
};

class PointsToAnalysis {
public:
    union AddrOf {
        struct { int field_0; int field_4; };
        char raw[8];
        AddrOf();
    };

private:
    static void __fastcall SetAddrOf(tagSYM *sym, AddrOf *list, AddrOf value);
    static void __fastcall CalcOffset(unsigned long &off, unsigned long kind, Tuple *a, Tuple *b);
    static AddrOf __fastcall FindSymToAddrOf(AddrOf const *list, tagSYM *sym);
    static AddrOf __fastcall GetAddrOf(tagSYM *sym, AddrOf const *list);
};

// @ 0x10236ca0 layout
void __fastcall PointsToAnalysis::SetAddrOf(tagSYM *sym, AddrOf *list, AddrOf value)
{
    if (sym->field_18 != 0) {
        sym->field_40 = value.field_0;
        sym->field_44 = value.field_4;
    } else {
        unsigned index = sym->field_3c;
        list[index - 1] = value;
    }
}

// @ 0x1022c1c0 layout
void __fastcall PointsToAnalysis::CalcOffset(unsigned long &off, unsigned long kind, Tuple *a, Tuple *b)
{
    if (kind == 0x52c) {
        off += (unsigned long)b->field_28;
    } else if (b == a) {
        off = (unsigned long)b->field_28 - off;
    } else {
        off -= (unsigned long)b->field_28;
    }
}

// @ 0x10229e20 exact
PointsToAnalysis::AddrOf::AddrOf() : field_0(0), field_4(0)
{
}

// @ 0x1022d2a0 open regalloc: the original keeps the symbol index in esi, this build folds it into the pointer offset
PointsToAnalysis::AddrOf __fastcall PointsToAnalysis::FindSymToAddrOf(AddrOf const *list, tagSYM *sym)
{
    unsigned index = sym->field_3c;
    PointsToAnalysis::AddrOf result;
    result.field_0 = ((int *)list)[index * 2 - 2];
    result.field_4 = ((int *)list)[index * 2 - 1];
    return result;
}

// @ 0x10233c10 open regalloc: the original keeps the return buffer in ecx and esi across both branches, this build spills it to a saved register and tail-duplicates the epilogue
PointsToAnalysis::AddrOf __fastcall PointsToAnalysis::GetAddrOf(tagSYM *sym, AddrOf const *list)
{
    if (sym->field_18 != 0) {
        PointsToAnalysis::AddrOf result;
        result.field_0 = sym->field_40;
        result.field_4 = sym->field_44;
        return result;
    }
    return FindSymToAddrOf(list, sym);
}
