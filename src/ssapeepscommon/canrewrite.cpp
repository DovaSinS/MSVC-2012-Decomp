#include "peephole.h"

tagSYM *__fastcall RegGetSubReg(tagSYM *, unsigned, unsigned);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int __fastcall LoMdGetOpeqPairs(Tuple *, LOOPEQS *);
int __fastcall PpSsaRewriteByLea(Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall SwapSrcs(Tuple *);
unsigned char __fastcall EquivType(void *, void *);

// The register class of a tuple operand: an integer register in {1,2} or a
// memory/spill form in {5,6}.  The original tests the low mask first and the
// high mask in a cold block, which is block placement rather than logic.
static bool OperandClassOk(unsigned char k)
{
    if (IsReg12(k))
        return true;
    return IsReg56(k);
}

// Reject a register operand whose assigned register is a floating-point
// register (RegAttrib bit 2) or that has no definition link.
static bool IntegerRegOperandOk(Tuple *op)
{
    SsaRegister *r = (SsaRegister *)op->reg;
    if (!r || r->kind != 1)
        return false;
    if (RegAttrib[r->number] & 4)
        return false;
    return op->prev != 0;
}

// Decide whether the SSA peephole at `op` may be rewritten.  `out` receives the
// resulting instruction.  Returns 1 on a rewrite, 0 otherwise.
// @ 0x10078f20 open other: the SSA/type decision chain and rewrite calls are reconstructed but the register allocation, stack frame and profiled block order are not
int __fastcall PpSsaCanRewrite(Tuple *t, Tuple *op, Tuple *ctx)
{
    unsigned char k = op->kind;
    if (!OperandClassOk(k))
        return 0;

    Tuple *prev = op->prev;
    Tuple *pp = 0;
    unsigned short prevType = 0;
    tagSYM *sub = 0;
    unsigned regDisp = 0;
    unsigned flag = 0;
    Tuple *src = 0;

    if (k == 1) {
        if (!IntegerRegOperandOk(op))
            return 0;
        if ((prev->field_14 & 3) != 2)
            return 0;
        pp = prev->prev;
        if (!pp)
            return 0;
        prevType = prev->type;
        if ((prevType & 0xfff) < (op->type & 0xfff))
            return 0;
        if (pp->field_2c != t->field_2c)
            return 0;
    } else {
        // A non-integer operand: the original recovers the register symbol of
        // ctx's operand and forms a narrower sub-register for the type of op.
        Tuple *ctxReg = (Tuple *)ctx->reg;
        if (!ctxReg || !ctxReg->reg)
            return 0;
        unsigned number = ((SsaRegister *)ctxReg->reg)->number;
        regDisp = number * 0x64;
        tagSYM *base = (tagSYM *)(tls_113f4 + regDisp);
        sub = RegGetSubReg(base, (unsigned)((op->type & 0xfff) << 3), 0);
        prev = op->prev;
        if (!prev)
            return 0;
        if (prev->field_28 != (int)sub &&
            ((tagSYM *)prev->field_28)->field_20 != sub->field_20)
            return 0;
        pp = prev->prev;
        if (!pp)
            return 0;
        prevType = op->type;
    }

    // The common tail: examine the opcode of the definition's predecessor.
    src = pp;
    unsigned opc = (unsigned)src->opcode;
    if (!opc || opc >= 0x4f5)
        return 0;
    SsaDefUses *uses = &tls_114cc[prev->field_14 >> 2];
    if (uses->count != 1)
        return 0;

    flag = (unsigned)(Opcode_dope[opc] & 0x1000);
    if (Opcode_dope[opc] & 0x40) {
        // branch to the reorder path
    } else if (g_10006910[opc * 0xb] != 0) {
        return 0;
    }
    if (Opcode_dope[opc] & 0x10000000) {
        // branch to the alternate rewrite path
    }
    if (opc != 0x13b) {
        if (opc != 0x26 && opc != 0x29e)
            return 0;
    }

    // Type-equivalence barriers in the destination.
    Tuple *dst = (Tuple *)prev->field_34;
    if (dst) {
        if (EquivType(&dst->type, &g_103e7370) ||
            EquivType(&dst->type, &g_103e736c) ||
            EquivType(&dst->type, &g_103e7368))
            return 0;
    }

    // Mask tests on the opcode's operand count and the source's operand.
    if ((Opcode_dope[opc] & 0x800) && Opcode_oprnum[opc] == 2) {
        Tuple *a = (Tuple *)src->src;
        if (a && a->next) {
            Tuple *b = (Tuple *)a->next->reg;
            if (b && b->kind == 1 && b->reg) {
                unsigned bn = ((SsaRegister *)b->reg)->number;
                if (!(RegAttrib[bn] & 4)) {
                    if (b->next && ((Tuple *)b->next)->prev)
                        return 0;
                }
            }
        }
    }

    // One rewrite swaps the two sources of a commutative instruction when the
    // surviving source is the same integer register as the derived sub-register.
    Tuple *swapOperand = (Tuple *)src->src;
    if (swapOperand && swapOperand->kind == 1 && swapOperand->reg &&
        ((SsaRegister *)swapOperand->reg)->kind == 1 && sub &&
        ((tagSYM *)sub)->field_20 == ((SsaRegister *)swapOperand->reg)->number) {
        if (!ItfUseOrDefInRange(t, t->prev, ctx)) {
            SsaRemoveAllUses(src);
            SwapSrcs(src);
            SsaAddAllUses(src);
            return 1;
        }
    }

    // Check whether the source instruction is used or defined in the range,
    // then dispatch the opcode-specific rewrite.
    LOOPEQS pairs;
    int npairs = LoMdGetOpeqPairs(src, &pairs);
    if (npairs != 1)
        return 0;
    if (ItfUseOrDefInRange(src, prev, ctx))
        return 0;
    if (PpSsaCanRewrite(src, ctx, ctx))
        return 0;

    if (flag == 0) {
        if (ItfUseOrDefInRange(src, prev, ctx))
            return 0;
    }
    if (opc == 0x29e || opc == 3 || opc == 0xf7 || opc == 0x75) {
        if (!PpSsaRewriteByLea(src))
            return 0;
    }

    // Build the replacement register symbols and return success.
    Tuple *s = (Tuple *)src->src;
    if (s && s->reg) {
        unsigned n = ((SsaRegister *)s->reg)->number;
        tagSYM *sym = (tagSYM *)(tls_113f4 + n * 0x64);
        ((Tuple *)ctx->field_34)->field_28 = (int)RegGetSubReg(sym, (unsigned)((src->type & 0xfff) << 3), 0);
    }
    *((Tuple **)ctx) = pp;
    return 1;
}
