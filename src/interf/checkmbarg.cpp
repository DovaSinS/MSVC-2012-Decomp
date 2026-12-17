// Checking for an MB argument.
#include "internal.h"

// @ 0x101cc9c0 exact
tagSYM *ItfCheckForMBarg(Tuple *t)
{
    Tuple *s = t->src;
    if (s && (s = s->next) && (s = s->next)) {
        unsigned mask = 1u << s->kind;
        if (mask & 6) {
            tagSYM *ns = (tagSYM *)s->field_24;
            ns = (tagSYM *)ns->field_18;
            if (ns && ns->field_8 == 0x524) {
                tagSYM *n2 = (tagSYM *)ns->field_30;
                if (n2->byte_c == 2) {
                    tagSYM *n3 = (tagSYM *)n2->field_24;
                    if (n3->byte_8 != 3)
                        return (tagSYM *)n3->field_c;
                }
            }
        }
    }
    return 0;
}
