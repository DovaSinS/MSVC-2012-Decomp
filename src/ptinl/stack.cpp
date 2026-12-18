#include "stacklocals.h"

extern __declspec(thread) unsigned tls_11530; // total size of automatic variables

// @ 0x1019d810 forced 0,3,1,2
void PtInlHasBigStackHelper(tagSYMBOL *sym)
{
    if (sym->IsAutomatic())
        tls_11530 += sym->size;
}
