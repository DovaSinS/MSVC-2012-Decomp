// Marking the intermediate loops in the interference information (lur.obj).
#include "lur.h"

namespace {

struct Flags {
    char pad_0[0xc];
    Flags *nested;                                 // 0xc
    char pad_10[0x2a];
    unsigned short bits;                           // 0x3a
};

struct Wrapper {
    char pad_0[0x24];
    Flags *flags;                                  // 0x24
};

struct InterfNode {
    Wrapper *wrapper;                              // 0
    char pad_4[0x10];
    InterfNode *next;                              // 0x14
    char pad_18[0xc];
    Flags *flags;                                  // 0x24
};

struct LurState {
    char pad_0[0x48];
    InterfNode *interf;                            // 0x48
};

} // namespace

// @ 0x101790b0 open regalloc: the profiled build keeps the node in EDX and the constant bit in ESI (with a push esi frame) and rotates the chain loop; this compiler keeps the bit in EDX and the node in EAX and emits the simple bottom-tested loop
void __fastcall LurIntermediateLoopInterfInfo(tagLOOP *loop)
{
    if (loop->nested)
        return;
    LurState *lur = (LurState *)loop->lur;
    if (!lur)
        return;
    InterfNode *node = lur->interf;
    if (!node)
        return;
    unsigned short bit = 1;
    Flags *flags = node->flags;
    flags->bits |= bit;
    flags->nested->bits |= bit;
    InterfNode *p = (InterfNode *)loop->field_44;
    while ((p = p->next) != 0)
        p->wrapper->flags->bits |= bit;
}
