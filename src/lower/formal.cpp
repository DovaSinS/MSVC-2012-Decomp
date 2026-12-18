// Lowering: accounting for the formal parameters of a function.
#include "globopt.h"

extern int tls_index;
extern int FWvmSafe;
extern int g_103fa7b8;
unsigned __fastcall datalloc(unsigned size);

struct FuncSym {
    char pad[0x20];
    unsigned flags;                 // +0x20
    char pad2[0x24];
    unsigned stackBytes;            // +0x48
};
struct FuncBlocks { Tuple *first; };
struct tagFUNC {
    FuncSym *sym;                   // +0
    FuncBlocks *blocks;             // +8
    char rest[0x20];
};

struct TlsState {
    char pad[0xdd18];
    unsigned vmSafe;
    char pad2[0x116bc - 0xdd1c];
    unsigned offset;
    unsigned field_116c0;
    unsigned field_116c4;
};
extern __declspec(thread) unsigned char tls_0[0x12000];

Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
void __fastcall MscStructParam(Tuple *t, tagFUNC *fn);
int __fastcall LoAllocFormalArgReg(Tuple *arg, Tuple *list, unsigned *size, unsigned *offset);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// @ 0x100645c0 open other: 150 bytes of this function live in the cold area and encode the VM-safe and x86-64 register-save rules with a chain of overlapping tests; this build covers the paths but with a different layout
void __fastcall LoProcessFormalParams(tagFUNC *fn)
{
    Tuple *entry = FindNext(fn->blocks->first, 0x17);
    MscStructParam(entry, fn);
    TlsState *st = (TlsState *)((char *)tls_0 + 0x850 - 0x850);
    if (!(fn->sym->flags & 0x400)) {
        unsigned flags = (fn->sym->flags & 2) | 4;
        st->vmSafe = flags + flags;
        st->offset = 0;
    }
    Tuple *p = FindNext(entry, 0x16);
    unsigned argSize = 8;
    unsigned offset = 0;
    while (p && p->opcode == 0x595) {
        Tuple *arg = (Tuple *)p->block;
        argSize = 8;
        offset = 0;
        if (arg) {
            if (LoAllocFormalArgReg(arg, p, &argSize, &offset))
                InsertAfter(p, (Tuple *)0);
            p = (Tuple *)p->block;
            continue;
        }
        st->field_116c0 = argSize;
        st->field_116c4 = st->offset;
        break;
    }
    unsigned total = 0;
    for (Tuple *a = entry->src; a; a = a->next) {
        if (a->kind == 1) {
            TupleType ty = a->type;
            total += (ty.bits & 0xfff) == 1 ? 0x100 : datalloc(ty.bits & 0xfff);
        }
    }
    fn->sym->stackBytes = total;
}
