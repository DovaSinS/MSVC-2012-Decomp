// Which functions are left uninstrumented by the buffer-overflow checker.
#include "fleet/bgi_s029.h"

// @ 0x101c8e30 open regalloc: the original keeps the flags word in edx across the call to HasEmptyBody and joins the common return; the build spills it to a callee-saved register and duplicates the return
int __fastcall ShouldNotInstrument(tagFUNC *fn)
{
    unsigned flags = *(unsigned *)((char *)fn + 0xe4);
    if (flags & 0x10000)
        return 1;
    if (HasEmptyBody(fn))
        return 1;
    tagSYMBOL *sym = *(tagSYMBOL **)fn;
    if (sym->flags_20 & 0x40000000)
        return 1;
    if (*(unsigned *)((char *)sym + 0x5c) & 0x2000000)
        return 1;
    if (sym->flags_20 & 0x400)
        return 1;
    return (flags >> 6) & 1;
}
