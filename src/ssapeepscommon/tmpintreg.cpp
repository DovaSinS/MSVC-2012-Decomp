// Scratch integer-register allocation for peephole rewrites.
class TupleType { public: unsigned bits; };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad[0x17];                 // 0x0d..0x23
    void *field_24;                 // 0x24
    void *field_28;                 // 0x28
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static void __fastcall Free(Tuple *);
};

struct ThreadState {
    char pad[0x113f4];
    void *state;
};

extern __declspec(thread) ThreadState tls_0;
extern TupleType g_103fa2dc;

int __fastcall PpSsaOperandTupleIsLive(Tuple *, Tuple *);

// @ 0x100e7220 open regalloc: the original keeps the argument in ebx, the new tuple in esi and the probe offset in edi, and stores MakePhysReg's TupleType through a pushed scratch slot
Tuple *__fastcall PpSsaAllocateTmpIntReg(Tuple *t)
{
    Tuple *r = Tuple::MakePhysReg(1, g_103fa2dc);
    for (unsigned off = 0x64; off <= 0x640; off += 0x64) {
        void *p = (char *)tls_0.state + off;
        r->field_24 = p;
        r->field_28 = p;
        if (!PpSsaOperandTupleIsLive(t, r))
            return r;
    }
    Tuple::Free(r);
    return 0;
}
