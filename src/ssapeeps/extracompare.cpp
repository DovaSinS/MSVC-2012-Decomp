#include <stddef.h>

struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[0x14];
    unsigned number;                 // +0x20
};

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[3];
    TupleType type;                  // 0x10
    unsigned field_14;               // 0x14
    Tuple *prev;                     // 0x18
    char pad2[0xc];
    tagSYM *reg;                     // 0x28
    int field_2c;                    // 0x2c
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
};

int __fastcall CmpLeafs(Tuple *a, Tuple *b);
Tuple *__fastcall MakeIntConst(TupleType ty, __int64 value);
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall PpExtraCompare(Tuple *t, Tuple *other, tagSYM **sym, int a, int b, int *flag);
int __fastcall PpSsaIsIntConst(Tuple *t, __int64 *value);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);

extern __declspec(thread) void *tls_114cc;

static int is_reg_operand(Tuple *t)
{
    return t && t->kind == 1 && t->reg && t->reg->opcode == 1;
}

// @ 0x1018b170 open layout: the profiled build moves the condition-code rewrite into a cold block at 0x102ceb72 behind a jump table; ours keeps it in line
int __fastcall PpSsaExtraCompare(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    int found = 0;
    if (t->opcode == 0x2a4) {
        if (!is_reg_operand(src) || !is_reg_operand(src->next))
            return 0;
        if (CmpLeafs(src, src->next))
            return 0;
        unsigned base = (src->next->type.bits >> 12) & 0x1f;
        if (((1u << base) & 0x1e) == 0)
            return 0;
        Tuple *konst = MakeIntConst(src->next->type, 0);
        PpSsaTupReplaceSrc(t, src, konst);
        t->opcode = MapOpcode(0x32);
        tagSYM *sym = 0;
        int flag = 0;
        Tuple *res = PpExtraCompare(t, 0, &sym, 1, 1, &flag);
        if (!res) {
            t->opcode = MapOpcode(0x2a4);
            PpSsaTupReplaceSrc(t, konst, src);
        }
        found = 1;
    } else {
        if (!is_reg_operand(src) || !is_reg_operand(src->next))
            return 0;
        __int64 value;
        if (!PpSsaIsIntConst(src->next, &value) || value != 0)
            return 0;
        // The cold rewrite: inspect the single use and change the condition code.
        unsigned idx = t->dst->field_14 >> 2;
        void *use = *(void **)((char *)tls_114cc + idx * 0xc);
        if (!use)
            return 0;
        Tuple *user = (Tuple *)((char *)use + 4);
        unsigned char cc = CCPTupCondcode(user);
        if (cc == 0)
            return 0;
        CCPChangeCC(user, (unsigned char)(cc - 1));
        SsaRemoveAllUses(t);
        Tuple::ReplaceSrc(t, src, src->next);
        t->opcode = MapOpcode(0x2a4);
        SsaAddAllUses(t);
        found = 1;
    }
    *out = t;
    return found;
}
