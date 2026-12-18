// Reject CSEs that would be cheaper to recompute (globopt.obj).
struct tagSYM;

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    struct { unsigned bits; } type;                  // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;
        struct { unsigned char field_24; unsigned char cseState;
                 unsigned char field_26; unsigned char field_27; };
    };
    void *reg;                                      // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char rest[0x24];

    static Tuple *__fastcall FindUse(Tuple *, Tuple **);
};

struct tagSig {
    char field_0[0x20];
    unsigned flags_20;
};

struct tagSYM {
    char field_0[4];
    tagSig *field_4;
    char field_8[0x10];
    Tuple *field_18;
};

unsigned char __fastcall GCAddIsInteriorPointer(Tuple *);
extern __declspec(thread) int tls_123f4;

// @ 0x10111310 open schedule: the original pushes ebx before esi, tests 0x514 ahead of the interior-pointer call, and puts the 0x51c and TLS paths in a cold piece; ours places those blocks differently
void __fastcall GoptCheckTooCheapCse(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode == 0x510 || t->cseState == 0x12)
        return;
    if (opcode == 0x517) {
        t->src->sym->field_18->cseState = 3;
        return;
    }
    if (opcode == 0x514) {
    unsigned base = (t->type.bits >> 12) & 0x1f;
    unsigned one = 1u << base;
    Tuple *src = t->src;
    if (base == 5) {
        if (((src->type.bits >> 12) & 0x1f) == 5 &&
            (unsigned short)t->type.bits >= (unsigned short)src->type.bits) {
            Tuple *dst = t->dst;
            t->cseState = 3;
            if (((one << (unsigned)dst->kind) & 6) && dst->sym->field_18) {
                Tuple *use;
                Tuple *u = Tuple::FindUse(t, &use);
                if (u && u->opcode == 0x50d) {
                    u = Tuple::FindUse(u, &use);
                    if (u && u->opcode == 0x545)
                        t->cseState = 0;
                }
            }
        }
        return;
    }
    if (tls_123f4) {
        if ((one & 0x1e) && (unsigned short)t->type.bits == 4 &&
            ((1u << ((src->type.bits >> 12) & 0x1f)) & 0x1e) &&
            (unsigned short)src->type.bits < 4)
            t->src->sym->field_18->cseState = 3;
        return;
    }
    if (src->kind == 2 && src->sym->field_4 &&
        (src->sym->field_4->flags_20 & 0x1000000))
        t->cseState = 3;
    }
    if (GCAddIsInteriorPointer(t)) {
        t->src->sym->field_18->cseState = 3;
        return;
    }
    if (opcode == 0x51c)
        t->src->sym->field_18->cseState = 3;
}
