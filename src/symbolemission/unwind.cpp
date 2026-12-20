#include "emission.h"
void UWEmitRecursiveUnwindInfo(tagWRAPRGN *);

// @ 0x1011a740 forced 0,1,2,3,4,5,7,8,9,10,11,12,13,14,15,16,6,17,18,19
void SymbolEmission::CreateEHTables(tagFUNC *root)
{
    tagFUNC *saved = tls_dccc;
    HandlerList *entry = root->handlers;
    tagFUNC *func = root;
    do {
        tls_dccc = func;
        for (RegionList *p = func->regions; p; p = p->next)
            UWEmitRecursiveUnwindInfo(p->region);
        do {
            if (func == root)
                func = 0;
            else
                entry = entry->next;
            if (tls_123f4 || !entry)
                break;
            int kind = entry->handler->kind;
            if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
                break;
        } while (true);
        func = entry && !tls_123f4 ? entry->handler->func : 0;
    } while (func);
    tls_dccc = saved;
}
