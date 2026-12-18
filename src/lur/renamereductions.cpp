#include "decls.h"
#include <intrin.h>

// @ 0x101ac130 open  regalloc: the original loads tls_index before fs:[0x2c], keeps the exit in ebx, the element in esi and the cell pointer in edi, and spills the result to [ebp-8]; this build reverses the TLS loads, keeps the result in ebx and moves the cell increment outside the loop
Tuple *__fastcall LurRenameReductions(tagLOOP *loop, Tuple *t, int n)
{
    (void)n;
    Tuple *result = 0;
    ReductionExit *e = loop->lur->field_58;
    if (!e)
        return result;
    int idx = tls_index;
    char *base = *(char **)(__readfsdword(0x2c) + idx * 4);
    tagCONS_CELL **cell = (tagCONS_CELL **)(base + 0xf05c);
    do {
        Tuple *element = e->field_4;
        result = sub_101ac190(t, element);
        LurListPush(result, element, cell++);
        e = e->next;
    } while (e);
    return result;
}
