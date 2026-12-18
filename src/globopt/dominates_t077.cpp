// Whether one instruction dominates another, using the dominator bit vectors on blocks.
class Tuple;
struct tagBLOCK;
struct tagBV;
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned bit);
tagBLOCK *__fastcall FindBlock(Tuple *t);

struct tagBLOCK {
    char pad_0[0x9c];
    tagBV *bv;                              // 0x9c
    char pad_a0[0x18];
    int number;                             // 0xb8
};

struct Ref {
    char pad_0[4];
    tagBLOCK *block;                        // 4
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 4
    int opcode;                             // 8
    unsigned char kind;                     // 0xc
    char pad_d[0x18];
    Ref *reg;                               // 0x28
};

enum { KIND_BLOCK = 0x19 };

// @ 0x1015a960 open regalloc: the build rotates the scan loop and keeps b in edi; the original keeps it in edx and tests the kind at the top
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b)
{
    if (!a)
        return 0;
    while (a->kind != KIND_BLOCK) {
        if (a == b)
            return 1;
        a = a->next;
        if (!a)
            return 0;
    }
    tagBLOCK *ab;
    if (a->reg)
        ab = a->reg->block;
    else
        ab = FindBlock(b);
    tagBLOCK *bb = FindBlock(b);
    if (!FbvTestBit(bb->bv, ab->number))
        return 0;
    return ab != bb;
}
