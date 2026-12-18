// Is a stack symbol sensitive to scope (stack.obj).
#include "internal.h"

struct ScopeSym {
    int field_0;
    int field_4;
    unsigned char byte_8;
    unsigned char byte_9;
    char pad_a[2];
    ScopeSym *field_c;
    char pad_10[0x24 - 0x10];
    int field_24;
};

extern TupleType g_103f3398;
extern TupleType g_103f339c;
extern TupleType g_103f33a0;

// @ 0x100cc8f0 open regalloc: the original keeps the symbol in esi and the result in edi; this compiler assigns them to edi and esi instead. The original also duplicates the 16-bit `(bits & 0xfff) <= 16` check into three case blocks while this compiler merges them. No /O or ltcg setting changes either.
int __fastcall StkIsScopeSensitiveLocal(tagSYM *sym)
{
    int ret = 0;
    ScopeSym *p = (ScopeSym *)sym->field_c;
    if (p->field_c->field_4 && p->byte_8 == 4 && (p->byte_9 & 2)) {
        TupleType &type = *(TupleType *)p;
        if (TupleType::EquivType(type, g_103f3398) ||
            TupleType::EquivType(type, g_103f339c) ||
            TupleType::EquivType(type, g_103f33a0)) {
            ret = 1;
        } else {
            unsigned bits = (unsigned)p->field_0;
            unsigned base = (bits >> 12) & 0x1f;
            if (base == 0xc) {
                if (((unsigned short)bits & 0xfff) <= 0x10) ret = 1;
            } else if (base == 0xd) {
                if (((unsigned short)bits & 0xfff) <= 0x10) ret = 1;
            } else if (base == 0xe) {
                if (((unsigned short)bits & 0xfff) <= 0x10) ret = 1;
            } else if (p->field_24 > 0x10) {
                ret = 1;
            }
        }
    }
    return ret;
}
