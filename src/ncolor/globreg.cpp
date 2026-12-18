// Adding loads and stores for a global register.
#include "fleet/tuple_s003.h"

extern "C" int __tls_index;
extern __declspec(thread) unsigned tls_dcbc;
extern __declspec(thread) unsigned tls_dcb0;

struct tagFUNC { char pad[0x48]; unsigned field_48; };
struct tagSYM { tagSYM *field_4; char pad[0xc]; void *field_10; };

typedef void (__fastcall *InsFn)(Tuple *, Tuple *);

extern "C" {
    Tuple *__fastcall sub_1008f8d0(Tuple *, tagSYM *);                   // Tuple::FindReg
    int __fastcall sub_100641c0(Tuple *);                                // Tuple::HasVolatile
    Tuple *__fastcall sub_10099400(Tuple *, int);                        // Tuple::Volatilize
    Tuple *__fastcall sub_100ce5b0(tagSYM *, tagSYM *, Tuple *);         // CmdInsertEnter
    Tuple *__fastcall sub_10186800(tagSYM *, tagSYM *, Tuple *);         // CmdInsertExit
    Tuple *__fastcall sub_100da230(int, Tuple *, void *, void *, InsFn); // MakeUnary
    Tuple *__fastcall sub_100dacf0(Tuple *);                             // Tuple::Copy
    void __fastcall sub_100db600(Tuple *, Tuple *);                      // Tuple::InsertAfter
}

// @ 0x10186760 open regalloc: the original keeps the tuple in ebx and the symbol in edi, shares one push of the tuple across both branches, and moves the rare MakeUnary/Volatilize blocks to a cold piece; the equivalent source does none of these under this compiler.
void __fastcall NColAddGlobregLoadStores(tagFUNC *func, Tuple *t, tagSYM *sym, Tuple *sym2)
{
    tagSYM *a = sym->field_4;
    unsigned line = t->line;
    tls_dcbc = line;
    if (line)
        tls_dcb0 = line + func->field_48;
    Tuple *reg = sub_1008f8d0(t->src, sym);
    if (reg && !sym2) {
        sub_100ce5b0(a, sym, t);
        if (!sub_1008f8d0(t->dst, sym))
            return;
    } else {
        if (reg) {
            Tuple *u = sub_100da230(0x510, reg, *(void **)&reg->type, sym2, (InsFn)Tuple::InsertBefore);
            if (sub_100641c0(sym2))
                sub_10099400(u, 0);
        } else {
            if (sym2) {
                Tuple *c = sub_100dacf0(reg);
                Tuple *u = sub_100da230(0x510, sym2, *(void **)&sym2->type, c, (InsFn)sub_100db600);
                if (sub_100641c0(sym2))
                    sub_10099400(u, 0);
            }
        }
        sub_10186800(a, 0, t);
    }
}
