// Finding the first load point at or after a tup number: tuples whose kind marks a block are searched for
// the symbol on their source and destination chains before the walk can stop.
#include "fleet/tuple_s003.h"

// The allocator's array of tuple lists, indexed by tup number.
extern __declspec(thread) Tuple **tls_f654;

// @ 0x100c99d0 open regalloc: the profiled build loads the symbol argument from [ebp+8] into edx before the kind
// regalloc: test and keeps it there for both FindSrcSym/FindDstSym calls; the plain build reloads it inside the
// regalloc: block handler, at each call. The profiled build also sends a found symbol back to the block test.
unsigned __fastcall NColLoadPoint(unsigned from, unsigned to, tagSYM *sym)
{
    Tuple *t = tls_f654[from];
    for (;;) {
        unsigned char kind = t->kind;
        if (kind == KIND_BLOCK || ((1u << kind) & 0xa0000)) {
            if ((t->flags & 1) &&
                (Tuple::FindSrcSym(t, sym) || Tuple::FindDstSym(t, sym))) {
                if (from < to) {
                    t = t->next;
                    ++from;
                    continue;
                }
                return from;
            }
            t = t->next;
            ++from;
            continue;
        }
        if (from < to) {
            t = t->next;
            ++from;
            continue;
        }
        return from;
    }
}
