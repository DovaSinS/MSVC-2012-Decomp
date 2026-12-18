// Global data-flow: killing lists of symbols.
#include "globopt.h"

void GdfKillSym(tagSYM *sym);

struct GdfSymList {
    GdfSymList *next;
    void *field_4;
    tagSYM *sym;
};

void GdfKillSymList(tagSYM *sym);

extern __declspec(thread) unsigned char tls_0[0xdf00];

// @ 0x101c2c50 exact
void GdfNoteDeadStore(Tuple *t)
{
    if (tls_0[0xdd85])
        tls_0[0xde66] = 1;
    tls_0[0xde64] = 1;
}
