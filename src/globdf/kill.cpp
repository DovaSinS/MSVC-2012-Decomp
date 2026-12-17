// Global data-flow: killing lists of symbols.
#include "../globopt/globopt.h"

void GdfKillSym(tagSYM *sym);

struct GdfSymList {
    GdfSymList *next;
    void *field_4;
    tagSYM *sym;
};

// @ 0x101c2c30 exact
void GdfKillSymList(tagSYM *sym)
{
    for (GdfSymList *p = (GdfSymList *)sym->field_3c; p; p = p->next)
        GdfKillSym(p->sym);
}

extern __declspec(thread) unsigned char tls_0[0xdf00];

// @ 0x101c2c50 open other: one byte differs in the TLS base/branch encoding; the two flag stores and their order match
void GdfNoteDeadStore(Tuple *t)
{
    if (!tls_0[0xdd85])
        return;
    tls_0[0xde66] = 1;
    tls_0[0xde64] = 1;
}
