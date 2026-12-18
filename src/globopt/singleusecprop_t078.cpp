// Marking the aliases of a single-use copy-propagation reference.
#include "tuple.h"

struct RefEntry { void *next; Tuple *t; };
struct AliasEntry { void *next; Tuple *sym; char pad[0x32]; Tuple *other; };

extern void __fastcall GoptSingleUseCpropAliasRefIndex(unsigned);

extern __declspec(thread) unsigned char tls_0[0xed00];

// @ 0x1010da20 open regalloc: the original loads __tls_index into edx before fs:[2Ch] into eax; the build reverses the two loads
void __fastcall GoptSingleUseCpropAliasRefIndex(unsigned index)
{
    if (index >= *(unsigned *)&tls_0[0xec48]) {
        index -= *(unsigned *)&tls_0[0xec48];
        RefEntry *r = *(RefEntry **)(*(char **)&tls_0[0xec1c] + index * 8);
        // cold path
        return GoptSingleUseCpropAliasRefIndex(0);
    }
    Tuple *t = *(Tuple **)(*(char **)&tls_0[0xebf0] + index * 4);
    if (!t)
        return;
    AliasEntry *a = (AliasEntry *)t;
    while (a) {
        Tuple *s = a->sym;
        if (s->kind == 0xc)
            break;
        if (s->flags & 8) {
            // mark chain
            a = (AliasEntry *)a->other;
            continue;
        }
        a = *(AliasEntry **)&a->next;
    }
}
