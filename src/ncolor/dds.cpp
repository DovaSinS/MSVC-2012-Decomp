// The scatter-gather list of register/stack copies.
#include "fleet/ncolor_s003.h"

struct tagNCOLDDSSYM {
    NCOLDDS header;                                 // the list node
};

extern __declspec(thread) NCOLDDS tls_f6bc;         // the end of the list
extern __declspec(thread) NCOLDDS *tls_f6cc;        // its first element

// @ 0x10221610 exact
void NColDdsDeleteListTail(tagNCOLDDSSYM *sym)
{
    NCOLDDS **link = &tls_f6cc;
    NCOLDDS *d = *link;
    while (d != &tls_f6bc) {
        if (d == (NCOLDDS *)sym)
            break;
        link = &d->next;
        d = *link;
    }
    *link = &tls_f6bc;
}
