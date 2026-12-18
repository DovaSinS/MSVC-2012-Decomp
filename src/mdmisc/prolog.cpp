// Prolog-byte accounting and prolog optimisation in the x86-64 lowering pass.
#include "tuple.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) char *tls_113f4;
int  __fastcall SSGetPASIndex(tagSYM *);
int  __fastcall FindSrcRegInterf(Tuple *, tagSYM *);
int  __fastcall FindDstRegInterf(Tuple *, tagSYM *);
int  __fastcall MdmCountPrologSavings(tagFUNC *, Tuple **, int, int *, Tuple **, unsigned long);
int  __fastcall MdmSavePrologBytes(tagFUNC *, Tuple *, int, int *, unsigned long, Tuple *);
extern unsigned long g_103fa808;
extern Tuple *__fastcall MakePhysReg(unsigned long, int, void *);
extern Tuple *__fastcall MakeUnary(unsigned long, int, Tuple *, Tuple *, void *, Tuple *);
extern void __fastcall InsertBefore(Tuple *, Tuple *);

struct tagFUNC {
    char pad[0x58];
    int field_58;
    char pad2[0x74 - 0x5c];
    void *field_74;
};

struct tagSYM {
    int field_0;
    tagSYM *field_4;
    unsigned char field_8;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned long field_20;
    int field_24;
    int field_28;
};

// Decide whether the register copy described by t2 can be folded into the prolog.
// @ 0x100b27d0 open other: interleaved clamp/TLS arithmetic not reproduced byte-exactly
int __fastcall MdmWillSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *t2,
                                      unsigned long arg4, long arg5, long *out)
{
    if (((1u << t2->kind) & 0x60) != 0 || t2->opcode == 0x4fc) {
        Tuple *s = t2->src;
        tagSYM *reg;
        if (!s || s->kind != 1 || !(reg = (tagSYM *)s->reg) ||
            reg->field_8 != 1 || reg->field_20 != 5)
            return 0;
        tagSYM *sym = (tagSYM *)t2->sym;
        if (!sym || !sym->field_c || !sym->field_c->field_4)
            return 0;
        int pas = SSGetPASIndex(sym->field_c->field_4);
        if (pas == 0)
            return 0;
        if ((sym->field_9 & 2) == 0)
            return 0;
        int offset = sym->field_28 + sym->field_c->field_4->field_18;
        if (arg5 == 0) {
            // Recompute the saving from the operand's own type.
            int kind = (t->type.bits >> 12) & 0x1f;
            if (((1u << kind) & 0x1e) != 0)
                return 0;
            offset = t2->field_24;
        } else {
            if (offset == 0)
                return 0;
            int limit = offset + 0x80;
            int under = (0xff < limit) ? -1 : 0;
            int after = offset - arg5;
            limit = after + 0x80;
            int over = (0xff < limit) ? -1 : 0;
            over = -over;
            under = -under;
            if (over != under) {
                if (over == 0)
                    return 0;
                offset = after;
            } else if (over != 0) {
                offset = after;
            }
            *out = offset;
        }
        if (offset <= 0)
            return 0;
        return (arg4 >= 9) ? 2 : 1;
    }

    if (func->field_58 != 0)
        return 0;
    if (func->field_74 != (void *)(tls_113f4 + 0x1f4))
        return 0;

    tagSYM *sym = (tagSYM *)t2->sym;
    if (!sym || !sym->field_c || !sym->field_c->field_4)
        return 0;
    if (SSGetPASIndex(sym->field_c->field_4) == 0)
        return 0;
    if ((sym->field_9 & 2) == 0)
        return 0;
    int offset = sym->field_28 + sym->field_c->field_4->field_18;
    *out = offset;
    return (offset > 0) ? 1 : 0;
}

// Count how many prolog bytes can be saved by folding register saves into pushes.
int __fastcall MdmCountPrologSavings(tagFUNC *func, Tuple **list, int flags, int *out1, Tuple **out2, unsigned long arg6);

// Choose between the ordinary and the push-based prolog, rewriting saves if profitable.
int __fastcall MdmOptimizeProlog(tagFUNC *func);
