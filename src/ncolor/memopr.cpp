// Does any source of a tuple have a memory operand modified in a lifetime?
#include "fleet/tuple_s003.h"

struct tagNCOLLIFETIME;
struct tagSYM;

int NColMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);

// @ 0x101874c0 open frame: the original reserves a dead 4-byte stack slot (push ecx / pop ecx) that this build leaves out; every other byte and branch already agrees, with only block placement and condition direction differing.
int NColAnySrcMemOprModifiedInLife(Tuple *t, tagNCOLLIFETIME *life, tagSYM *sym)
{
    int result = 0;
    for (Tuple *src = t->src; src; src = src->next) {
        unsigned char kind = src->kind;
        if (kind == 2 || kind == 6) {
            result = NColMemOprModifiedInLife(src, life, sym);
            if (result)
                return 1;
        }
    }
    return result;
}
