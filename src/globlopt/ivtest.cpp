// Testing whether a tuple defines an induction variable.
#include "tuple.h"

extern const unsigned __int64 BIT_masks[];

struct IVSym {
    char field_0[0x20];
    unsigned bit;
};

#pragma pack(push, 1)
struct IVNode {
    int key;
    unsigned __int64 bits;
    IVNode *next;
};
#pragma pack(pop)

struct SchedState {
    char pad[0xdd84];
    IVNode *head;
};
extern __declspec(thread) SchedState tls_8;

// @ 0x1015f0b0 open regalloc: the original routes the result through al and a stack temp, keeps the key in ecx and tests it at the top of the loop; the build uses bl/eax and rotates the loop.
unsigned char __fastcall LoptIsInductionVariable(Tuple *t)
{
    unsigned char result = 0;
    if ((1u << t->kind) & 6) {
        IVSym *sym = (IVSym *)t->sym;
        unsigned bit = sym->bit;
        IVNode *node = tls_8.head;
        if (node) {
            int key = bit & ~0x3f;
            while (node->key < key)
                node = node->next;
            if (node->key == key && (BIT_masks[bit & 0x3f] & node->bits))
                result = 1;
        }
    }
    return result;
}
