// Is a stack location in an interface set, directly or through a symbol it overlays.
#include "internal.h"

struct tagSYMLIST {
    tagSYMLIST *next;       // +0
    tagSYM *sym;            // +4
};

int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned pas);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);

// @ 0x100dcf70 layout
int __fastcall ItfStackLocIsMemberOfPas(tagSYM *sym, unsigned pas)
{
    if (ItfIsMemberOfPas(sym, pas))
        return 1;
    unsigned char kind = sym->byte_8;
    if (kind == 4 || kind == 5 || kind == 3 || kind == 6) {
        for (tagSYMLIST *o = StkGetOverlayedSyms(sym); o; o = o->next) {
            if (((unsigned char *)o->sym)[9] & 2) {
                if (ItfIsMemberOfPas(o->sym, pas))
                    return 1;
            }
        }
    }
    return 0;
}
