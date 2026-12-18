// The warning passes' symbol lists.
#include "fleet/warn_s075.h"

extern __declspec(thread) WRNSYMLIST *tls_1155c;    // the list of free nodes

// @ 0x101ecb20 exact
WRNSYMLIST *__fastcall WrnSymListNodeAlloc()
{
    WRNSYMLIST *p = tls_1155c;
    if (p) {
        tls_1155c = p->next;
    } else {
        p = (WRNSYMLIST *)getmem(8, 8);
    }
    return p;
}

// @ 0x101ecb60 exact
void __fastcall WrnSymListNodeFree(WRNSYMLIST *p)
{
    p->next = tls_1155c;
    tls_1155c = p;
}

// @ 0x101ec690 open schedule: the build hoists the p->sym store just after the call; the original sinks it past pop edi
void __fastcall WrnAddToSymList(WRNSYMLIST **list, tagSYM *sym)
{
    WRNSYMLIST *p = WrnSymListNodeAlloc();
    p->sym = sym;
    WRNSYMLIST *old = *list;
    *list = p;
    p->next = old;
}

// @ 0x101ecaf0 exact
void __fastcall WrnRemoveFromSymList(WRNSYMLIST **list, tagSYM *sym)
{
    WRNSYMLIST *p = *list;
    WRNSYMLIST *prev = 0;
    if (p->sym != sym) {
        do {
            prev = p;
            p = p->next;
        } while (p->sym != sym);
    }
    if (prev)
        prev->next = p->next;
    else
        *list = p->next;
    WrnSymListNodeFree(p);
}
