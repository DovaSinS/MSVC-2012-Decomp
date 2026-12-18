#include "flowblocks.h"

struct StateEntry {
    struct _eh_info *info;
    int state;
    StateEntry *next;
};
struct CondVar {
    CondVar *next;
    tagSYM *sym;
};
extern __declspec(thread) CondVar *tls_db4c;
extern __declspec(thread) int tls_dbf8;
extern __declspec(thread) StateEntry *tls_dbfc;

// @ 0x10085240 exact
void EhPopState(Tuple *, tagBLOCK *)
{
    tls_dbfc = tls_dbfc->next;
    if (tls_dbfc->info)
        tls_dbf8 = tls_dbfc->state;
    else
        tls_dbf8 = -1;
}

// @ 0x1018e970 forced 0,3,4,6,7,1,2/5
int SymIsEHCondVar(tagSYM *sym)
{
    for (CondVar *item = tls_db4c; item; item = item->next)
        if (item->sym == sym)
            return 1;
    return 0;
}
