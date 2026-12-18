// Give a register tuple its new type, rebuilding the physical register if needed.
class TupleType { public: unsigned bits; };

struct tagSYM {
    char pad[0x20];
    int field_20;                   // 0x20
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad[3];                    // 0x0d..0x0f
    unsigned short type;            // 0x10
    char pad2[0x16];                // 0x12..0x27
    volatile int field_28;          // 0x28
};

extern "C" tagSYM *__fastcall sub_10066c50(tagSYM *, void *, int);   // RegGetSubReg
extern "C" Tuple *__fastcall sub_10142170(Tuple *, Tuple *, TupleType, int); // SzoRetypeLeaf
#define RegGetSubReg sub_10066c50
#define SzoRetypeLeaf sub_10142170

struct ThreadState {
    char pad[0x113ec];
    tagSYM *table;
};

extern __declspec(thread) ThreadState tls_8;

// @ 0x1008e190 open regalloc: the original keeps t in ebx, the new type in esi and the register-table entry in edi, and reuses RegGetSubReg's pushed argument for SzoRetypeLeaf; this compiler keeps the type in a caller-saved register and pushes both arguments afresh
void __fastcall PpSsaRetypeReg(Tuple *t, TupleType newtype)
{
    if (!t)
        return;
    unsigned bits = newtype.bits;
    if (((t->type ^ bits) & 0xfff) == 0)
        return;
    tagSYM *kind = *(tagSYM **)((char *)t->field_28 + 0xc);
    tagSYM *sym = (tagSYM *)((char *)tls_8.table + kind->field_20 * 0x64);
    t->field_28 = (int)RegGetSubReg(sym, (void *)((bits & 0xfff) << 3), 0);
    TupleType nt;
    nt.bits = bits;
    SzoRetypeLeaf(t, 0, nt, 0);
}
