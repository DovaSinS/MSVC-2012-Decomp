// Switch lowering and operand-to-temporary lowering in lowerw.obj.
#include "fleet/lowerw_s007.h"

extern "C" void __fastcall WvmLoSwitch(tagFUNC *func, Tuple *t, unsigned char flag);
extern "C" void __fastcall WvmLowerSrcIndir(Tuple *t, int flag);
extern "C" void __fastcall WvmLowerSymToTmp(Tuple *t, void *sym);

// @ 0x101f3bd0 open regalloc: the original keeps the loop pointer in EDX and lives without ESI until the loop body
void __fastcall WvmLowerSwitches(tagFUNC *func)
{
    void *cfg = *(void **)((char *)func + 8);
    void *order = *(void **)((char *)cfg + 4);
    Tuple *end = *(Tuple **)((char *)order + 0x20);
    void *first = *(void **)cfg;
    void *block = *(void **)((char *)first + 0x1c);
    Tuple *t = *(Tuple **)((char *)block + 4);
    while (t != end) {
        if (*(int *)((char *)t + 8) == 0x550)
            WvmLoSwitch(func, t, 1);
        t = *(Tuple **)((char *)t + 4);
    }
}

// @ 0x101f3b10 open frame: the original has an EBP frame with two ECX home slots; plain source has no frame
void __fastcall WvmLowerSrcToTmp(Tuple *t, Tuple *src)
{
    unsigned kind = src->kind;
    unsigned mask = 1u << kind;
    if (mask & 0x180)
        return;
    if (kind == 6) {
        WvmLowerSrcIndir(t, 1);
        return;
    }
    if ((1u << kind) & 0x18)
        return;
    WvmLowerSymToTmp(t, (void *)src->field_24);
}
