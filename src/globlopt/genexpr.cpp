// Building the address-mode expression of a tuple: a data address or an integer constant, then an add.
#include "tuple.h"

struct tagBV { char pad_0[4]; unsigned char pool_kind; };
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
extern __declspec(thread) tagBV *tls_dd94;

extern const unsigned SymAddressOpcode[];
Tuple *MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                     void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x20];
    void *field_20;
    char field_24[0x3a - 0x24];
    unsigned short field_3a;
};
#pragma pack(pop)

// @ 0x1019fe80 open frame: the original reserves a second unused stack slot with push ecx and places the MakeDataAddr block in the cold area; no source form reproduces both
Tuple *LoptGenAddressModeExpressionCommon(Tuple *a, Tuple *b, TupleType type)
{
    Tuple *data = 0;
    Tuple *offset = 0;
    Tuple *src = (Tuple *)b->field_2c;
    if (src)
        data = Tuple::MakeDataAddr(SymAddressOpcode[(unsigned char)src->opcode], (tagSYM *)src);
    if (b->field_38)
        offset = Tuple::MakeIntConst(type, b->field_38);

    if (data) {
        if (offset) {
            Tuple *sum = MakeHshBinary(0x52c, type, data, offset, Tuple::InsertBefore, a);
            data = sum->dst;
            tagSYM *sym = (tagSYM *)data->sym;
            sym->field_3a |= 2;
            SbvSetBit(tls_dd94, (unsigned long)sym->field_20);
        }
    } else
        data = offset;
    return data;
}
