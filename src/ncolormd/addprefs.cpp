// Fold the register preferences of one instruction into the tuple that starts a copy/merge chain. The two register
// operands of the compared instruction are inspected; class 5/6 registers (rbp/r13 and r12) map to the anti-preference
// sets, which are looked up in the per-function copy of the machine state.
struct tagBV { int field_0; unsigned char pool_kind; unsigned char pad[3]; };
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern __declspec(thread) unsigned char tls_0[0x12000];

extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12MasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefRBPR13MasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12RBPR13MasterBv;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    unsigned type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line, field_22;
    Tuple *sym;
    int reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    tagBV *field_44;
    char pad[0xb0];
};

#define TLV(off) (*(tagBV **)&tls_0[off])

static int RegClass(Tuple *t) {
    if (!t) return 0;
    unsigned reg = (unsigned char)t->kind;
    unsigned bit = (1u << (reg + 1)) & 0x60;
    return bit != 0;
}

// @ 0x10069010 open regalloc: the original uses edi/ebx for the two tuple arguments and keeps the anti-preference result in a pushed scratch slot; the compiler spreads the operands differently and the profile moves the tail blocks away.
void __fastcall NColMdAddToPreferences(Tuple *t, Tuple *other, tagBV *bv) {
    Tuple *p = t->sym;
    if (!p) return;
    unsigned long target = (unsigned long)t;
    unsigned long zero = 0;

    tagBV *result = bv;
    if (other->opcode == 0x114) {
        Tuple *s = other->src;
        if (s && RegClass(s)) {
            if (s->src == t)
                result = NColMdAntiPrefRBPR13MasterBv.value;
            else if (s->dst == t)
                result = NColMdAntiPrefR12MasterBv.value;
        }
    } else if (other->opcode == 0x13b) {
        Tuple *s = other->src;
        if (s && RegClass(s)) {
            if (s->src == t && s->dst == (Tuple *)zero && s->field_38 == (int)zero)
                result = NColMdAntiPrefRBPR13MasterBv.value;
            else if (s->dst == t && s->field_38 == (int)zero)
                result = NColMdAntiPrefR12MasterBv.value;
        }
        Tuple *d = other->dst;
        if (d && RegClass(d) && d->src == t && d->dst == (Tuple *)zero)
            result = NColMdAntiPrefR12RBPR13MasterBv.value;
    }

    if (!result) return;
    tagBV *cur = p->field_44;
    if (cur) {
        tagBV *ap = TLV(0x119cc);
        if (cur == ap) return;
        if (cur == TLV(0x119c8)) {
            p->field_44 = TLV(0x119d0);
            return;
        }
    }
    p->field_44 = result;
}
