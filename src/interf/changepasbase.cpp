// Replacing a symbol in the PAS equivalence lists (interf.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned char tls_ebc0;
extern __declspec(thread) unsigned tls_ec48;
struct PasList {
    PasList *next;
    tagSYM *sym;
};
extern __declspec(thread) PasList **tls_ebf0;
extern __declspec(thread) struct PasHead *tls_ec30;

struct PasHead {
    char pad_0[0x38];
    PasList *list;
};

// @ 0x10180440 open regalloc: the original keeps the thread block in esi, the new symbol in ebx and the old one in edx, then spills the list cursor; this build keeps the old symbol in ebx and orders the two list walks differently
void __fastcall ItfChangePasSymEquivBase(tagSYM *oldSym, tagSYM *newSym)
{
    if (!tls_ebc0)
        return;
    for (unsigned i = 1; i < tls_ec48; i++) {
        PasList **p = &tls_ebf0[i];
        while (*p) {
            if ((*p)->sym == oldSym) {
                (*p)->sym = newSym;
                break;
            }
            p = &(*p)->next;
        }
    }
    if (!tls_ec30)
        return;
    for (PasList **p = &tls_ec30->list; *p; p = &(*p)->next) {
        if ((*p)->sym == oldSym) {
            (*p)->sym = newSym;
            break;
        }
    }
}
