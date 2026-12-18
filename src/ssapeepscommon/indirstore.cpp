#include "peephole.h"

TupleType *__fastcall get_tupleType(Tuple *);
unsigned short __fastcall get_tupleTypeSize(TupleType *);
TyBaseType __fastcall get_tupleTypeBaseType(TupleType *);
unsigned char __fastcall get_kind(Tuple *);
int __fastcall PpSsaIndir1Covers2(Tuple *, Tuple *);
int __fastcall MscCanReplaceMemWithReg(Tuple *, Tuple *, int, int);
int __fastcall MscCanResizeRegisterToSize(Tuple *, unsigned);
int __fastcall PpSsaTupDominatesIndir(Tuple *, Tuple *, Tuple *);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *);
int __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);

// Replace an indirect store through a memory operand by a register store when
// a covering definition can be shown to dominate and propagate forward.
// @ 0x100730b0 open other: the covering/propagation decision chain is reconstructed but the exact instructions, registers and profiled block order are not
int __fastcall PpSsaIndirStore(Tuple *t, Tuple **out)
{
    Tuple *dst = (Tuple *)t->dst;
    if (!dst || (((unsigned)dst->block) & 0x2100))
        return 0;

    Tuple *first = dst->src;      // the value being stored
    Tuple *second = dst->dst;     // the address operand
    Tuple *candidate = 0;

    // The store's value must be an integer register with an SSA definition.
    if (first) {
        if (IsReg12(first->kind) || IsReg56(first->kind)) {
            if (first->kind == 1 && first->reg &&
                ((SsaRegister *)first->reg)->kind == 1 &&
                !(RegAttrib[((SsaRegister *)first->reg)->number] & 4) &&
                first->prev)
                candidate = first;
        }
    }

    // The address operand is examined in a second pass when present.
    if (second) {
        Tuple *alt = 0;
        if (IsReg12(second->kind) || IsReg56(second->kind)) {
            if (second->kind == 1 && second->reg &&
                ((SsaRegister *)second->reg)->kind == 1 &&
                !(RegAttrib[((SsaRegister *)second->reg)->number] & 4) &&
                second->prev)
                alt = second;
        }
        if (!candidate)
            return 0;
        if (alt) {
            // Prefer whichever definition reaches farther in the use list.
            SsaDefUses *ua = &tls_114cc[candidate->field_14 >> 2];
            SsaDefUses *ub = &tls_114cc[alt->field_14 >> 2];
            if (ub->count > ua->count)
                candidate = alt;
        }
    }
    if (!candidate)
        return 0;

    // The definition must be a single-use load of a register symbol.
    Tuple *def = candidate->prev;
    if (!def)
        return 0;
    unsigned defNo = def->field_14 >> 2;
    if (defNo > 0x100 || tls_114cc[defNo].count <= 0)
        return 0;

    // Walk the definition's use list looking for the SSA tuple to rewrite.
    char *table = (char *)tls_113f4;
    int *counts = (int *)(table + 0x114cc - 0x113f4);
    (void)counts;
    int n = tls_114cc[defNo].count;
    for (int i = 0; i < n; ++i) {
        Tuple *use = ((Tuple **)((char *)tls_114cc[defNo].list + i * 8))[1];
        if (use == candidate)
            continue;
        Tuple *u = use->src;
        if (!u || u->kind == 6)
            continue;
        u = u->next;
        while (u) {
            // Only integer-register definitions of matching type can cover the
            // memory operand.
            if (((unsigned)u->block) & 0x100)
                break;
            if (get_kind(u) != 0xc)
                break;
            if ((u->type & 0xfff) > (candidate->type & 0xfff))
                break;
            TupleType *ut = get_tupleType(u);
            TupleType *ct = get_tupleType(candidate);
            bool same = ((ut->value & 0x1f000) == (ct->value & 0x1f000));
            if (TupleType::EquivType(*ut, *ct) && same) {
                if (!PpSsaIndir1Covers2(def, u)) {
                    if (MscCanReplaceMemWithReg(u, use, 0, 1) &&
                        MscCanResizeRegisterToSize(use->src, (unsigned short)u->type) &&
                        PpSsaTupDominatesIndir(def, candidate, u) &&
                        PpCanPropagateForward(def, candidate) &&
                        PpCanPropagateForward(def, u)) {
                        TupleType rebuilt(TYBASE_DEFAULT, get_tupleTypeSize(get_tupleType(u)));
                        Tuple *copy = Tuple::Copy(u, MEMPOOL_DEFAULT);
                        if (PpSsaTupReplaceSrc(candidate, copy, 0)) {
                            *out = def;
                            return 1;
                        }
                    }
                }
            }
            u = u->next;
        }
    }
    return 0;
}
