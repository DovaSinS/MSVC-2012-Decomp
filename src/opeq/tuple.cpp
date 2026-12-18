// Operand equality for the global optimiser: decide whether two uses of a value are the same
// computation and, when they are, rewrite the tuple stream.
//
// The original is a profiled build.  Its twelve-case switch is a two-level jump table (a byte
// of case numbers into g_1004e1bc, then a dword of targets at g_1004e1a8), and both the register
// assignment and the placement of its blocks follow the profile.  The builds used here have no
// profile data, so the code below records the reconstructed logic rather than a claimed match.
// @ 0x1004de80 open other: profiled 840-byte switch, two-level opcode jump table, profile-chosen registers and block order
#include <stddef.h>

enum tagMEMPOOL { MEMPOOL_DEFAULT };
enum FPMOperation { FPMOperationMul = 3 };

class Tuple;

struct tagSYM {
    unsigned bits;                  // 0x00
    void *field_4;                  // 0x04
    unsigned short field_8;         // 0x08: 3 means the symbol has a defining instruction
    unsigned char field_a, field_b; // 0x0a
    void *field_c;                  // 0x0c
    void *field_10;                 // 0x10
    void *field_14;                 // 0x14
    Tuple *field_18;                // 0x18: tuple that defines this symbol
    char rest[0x28];
};

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int __thiscall IsCompatibleWith(const TupleType &) const;
};

class Tuple;
typedef void (__fastcall *CgiInsertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: bit 0 means an instruction
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18: use/def link
    void *block;                    // 0x1c
    unsigned short line, field_22;  // 0x20
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char rest[0x20];

    static Tuple *__fastcall MakeBinary(unsigned, TupleType, Tuple *, Tuple *, Tuple *, CgiInsertion, Tuple *);
    static Tuple *__fastcall MakeUnary(unsigned, TupleType, Tuple *, Tuple *, CgiInsertion, Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
    static void __fastcall Replace(Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *, Tuple *);
    static void __fastcall CopyDebugTags(Tuple *, Tuple *);
    static int __fastcall ReadsVolatile(Tuple *);
    static Tuple *__fastcall Volatilize(Tuple *, int);
    static Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
    static Tuple *__fastcall MakeTmpReg(TupleType);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
};

// The state of one operand-equality search, shared by opeq_tuple and deep_opeq.
struct deep_search_info {
    Tuple *t;               // 0x00
    Tuple *dst;             // 0x04
    Tuple *candidate;       // 0x08
    Tuple *candidateSrc;    // 0x0c
    int count;              // 0x10
    unsigned opcode;        // 0x14
};

int __fastcall deep_opeq(Tuple *, int, deep_search_info *);
Tuple *__fastcall nop_const(Tuple *);
Tuple *__fastcall opeq_optimize(Tuple *);
int __fastcall opeq_tryToCreateOpeq(Tuple *, Tuple *);
void __fastcall opeq_xform(Tuple *, Tuple *, Tuple *, Tuple *);
unsigned __fastcall MapOpcode(unsigned);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);

// True when a leaf is an operand the equality walk is interested in: (1 << kind) & 6.
static int InterestingKind(unsigned char kind)
{
    return ((1u << kind) & 6) != 0;
}

void __fastcall opeq_tuple(Tuple *t, deep_search_info *dsi)
{
    for (;;) {
        Tuple *src;
        unsigned char kind;
        Tuple *def = 0;
        unsigned opcode = 0;

        if (t->type.BaseType() == 5) {
            // For this base type the leaf to inspect is the destination, not the source.
            if (t->dst->kind != 1)
                return;
            src = t->dst;
            kind = 1;
        } else {
            src = t->src;
            kind = src->kind;

            if (kind == 1 && src->reg) {
                tagSYM *sym = src->sym;
                if ((unsigned char)sym->field_8 == 3 && sym->field_18) {
                    def = sym->field_18;
                    opcode = def->opcode;
                }
            }
            if (!def) {
                // The operand may instead be defined by the instruction on the use/def link.
                if (!InterestingKind(kind))
                    return;
                def = t->prev;
                if (!def || !(def->flags & 1))
                    return;
                Tuple *d = def->dst;
                if (!d || !InterestingKind(d->kind))
                    return;
                if (d->sym != src->sym)
                    return;
                opcode = def->opcode;
            }
        }

        if (!def || (unsigned)(opcode - 0x52c) > 0xb)
            return;

        dsi->t = t;

        switch (opcode) {
        // Build one instruction out of two equal computations.  deep_opeq walks the operand
        // tree; on success the source is joined with the destination into a new binary op.
        case 0x52c: case 0x52d: case 0x52f:
        case 0x534: {
            dsi->opcode = opcode;
            dsi->count = 0;
            dsi->dst = t->dst;

            if (!deep_opeq(src, 0, dsi))
                return;
            if (src->kind != 1 || !src->reg)
                return;
            tagSYM *sym = src->sym;
            if ((unsigned char)sym->field_8 != 3 || !sym->field_18)
                return;

            Tuple *joined = Tuple::MakeBinary(opcode, t->type, src, t->dst, src, 0, 0);
            if (Tuple::ReadsVolatile(t->dst)) {
                Tuple *v = Tuple::Volatilize(joined, 0);
                v->opcode = MapOpcode(opcode);
                return;
            }
            Tuple::CopyDebugTags(joined, t);
            Tuple::Replace(t, joined);

            if (def->opcode != 0x52d && dsi->count)
                joined->opcode = MapOpcode(0x52c);

            Tuple *cand = dsi->candidate;
            if (cand && cand->type.BaseType() != 5) {
                Tuple *folded = nop_const(cand);
                Tuple::ReplaceSrcMemOpt(cand, dsi->candidateSrc, folded);
                opeq_optimize(joined);
            }
            return;
        }

        // Floating-point multiply: an add that the target cannot turn into a multiply itself
        // is rewritten to a multiply when the slow path is not allowed.
        case 0x52e:
            dsi->opcode = 0x52c;
            if (def->opcode == 0x52c && !FPMOperationIsAllowed(FPMOperationMul)) {
                Tuple *cand = dsi->candidate;
                if (cand)
                    cand->opcode = MapOpcode(0x52e);
            }
            return;

        // Commutative operations: compare the two operands in both orders and either fold the
        // two instructions together or exchange their operands with opeq_xform.
        case 0x530: case 0x531: case 0x532: case 0x533:
        case 0x535: case 0x536: case 0x537: {
            if (def->src && def->src->next &&
                t->type.IsCompatibleWith(def->src->next->type) &&
                !Tuple::CmpLeafs(def->src->next, t->dst) &&
                t->type.IsCompatibleWith(def->type) &&
                (opcode != 0x537 || t->type.bits != def->type.bits)) {
                if (opeq_tryToCreateOpeq(t, def))
                    continue;   // restart at the top of the loop
            }
            if (def->src && !Tuple::CmpLeafs(def->src, t->src))
                opeq_xform(t, def->src, def, t->src);
            return;
        }

        // One of the cases instead materialises a temporary for the destination, copies it
        // with a different leaf type and volatilises the result so the two computations can no
        // longer be mistaken for each other:
        //     tmp = MakeTmpReg(def->dst->type);
        //     copy = ChangeLeafType(Copy(t->dst, MEMPOOL_DEFAULT), def->type);
        //     unary = MakeUnary(0x510, def->type, def->dst, copy, 0, 0);
        //     ReplaceDstMemOpt(def, def->dst, unary, tmp);
        //     Volatilize(unary, 0);
        //     SymSetSyDef(tmp->sym, def);
        // The opcode that selects it is one of the twelve above; the profile-driven table makes
        // the exact grouping impossible to recover from the plain build.

        default:
            return;
        }
    }
}
