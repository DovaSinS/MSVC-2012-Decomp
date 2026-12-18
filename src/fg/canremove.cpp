// Whether a label tuple can be removed.
#include "tuple.h"

#pragma pack(push, 1)
struct BlockBits {
    char pad[0x3f];
    unsigned char field_3f;
    char pad2[7];
    unsigned short flags;
};
#pragma pack(pop)

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10748;

Tuple *__fastcall FindPrevInstr(Tuple *);
Tuple *__fastcall FindNextInstr(Tuple *);

// @ 0x10048d50 open layout: the instructions match but the build keeps the compiler-phase branch inline while the original moves it to the cold area
unsigned char __fastcall FgCanRemoveLabel(Tuple *t)
{
    unsigned char result = 0;
    BlockBits *block = (BlockBits *)t->block;
    if (tls_1073c == 2) {
        if (!tls_10748)
            return 0;
        Tuple *prev = FindPrevInstr(t);
        if (prev && prev->kind == 0x14 && prev->opcode == 0x58f &&
            *(int *)(prev->field_28 + 4) == 0xf)
            return 0;
        Tuple *next = FindNextInstr(t);
        if (next && next->kind == 0x14 && next->opcode == 0x58f &&
            *(int *)(next->field_28 + 4) == 0x10)
            return 1;
        return 0;
    }
    if (!block->field_3f && !(block->flags & 1))
        result = 1;
    return result;
}
