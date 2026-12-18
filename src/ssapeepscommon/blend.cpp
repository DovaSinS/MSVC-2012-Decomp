extern __declspec(thread) char tls_0[];

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    union { volatile int field_28; TupleType *type28; }; // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

extern const TupleType g_103e8184, g_103e8188, g_103e818c;
extern const unsigned long Opcode_dope[];
unsigned long __fastcall MapOpcode(unsigned long);

// @ 0x101b2430 open other: the opcode-to-blend dispatch, its EquivType checks and the cold blocks at 0x102ccc9d and beyond are not reproduced exactly.
int __fastcall PpSsaShuffleToBlend(Tuple *t, Tuple **out)
{
    if (!tls_0[0xbab])
        return 0;

    Tuple *src = t->src;
    if (!src || !src->next || !src->next->next)
        return 0;
    Tuple *candidate = src->next->next;
    if (candidate->kind != 7)
        return 0;

    unsigned op = t->opcode - 0x28c;
    if (op > 2) {
        op -= 0xe3;
        if (op > 1) {
            op -= 0x65;
            if (op != 0 && op != 1)
                return 0;
        }
    }

    TupleType *ty = candidate->type28;
    unsigned char kind = candidate->field_24;
    unsigned mask;
    if (TupleType::EquivType(*ty, g_103e8184) || TupleType::EquivType(*ty, g_103e8188)
        || TupleType::EquivType(*ty, g_103e818c)) {
        mask = 0xc;
    } else {
        mask = kind & 0xbb;
        if (mask == 0x30)
            mask = 0xc;
        else if (mask == 0x12)
            mask = 3;
        else
            return 0;
    }

    unsigned opcode = 0x241;
    if (Opcode_dope[t->opcode] & 0x4000000)
        opcode = 0x2e7;
    else if (mask == 0xc)
        opcode = 0x2e6;

    candidate->field_2c = 0;
    candidate->field_28 = (int)mask;
    t->opcode = MapOpcode(opcode);
    *out = t->next;
    return 1;
}
