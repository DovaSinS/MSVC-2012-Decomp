#include "ssa.h"

struct SsaDefUses { unsigned count; unsigned capacity; void *list; };

extern const long long Opcode_dope[];
extern const unsigned long RegAttrib[];
extern __declspec(thread) int tls_index;
extern __declspec(thread) SsaDefUses *tls_114cc;

void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);

typedef Tuple *(__fastcall *PropCB)(Tuple *, Tuple *, Tuple *);
int __fastcall PpCanPropagateBackward(Tuple *, Tuple *, Tuple *, Tuple *, PropCB);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *);
void __fastcall UnlinkSrc(Tuple *, Tuple *);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
void __fastcall Remove(Tuple *, int);
void __fastcall SzoRetypeLeaf(int, Tuple *, void *);
int __fastcall RegGetSubRegIfCan(int, int);
void __fastcall SwapSrcs(Tuple *);
void __fastcall PpSsaTupReplaceDst(Tuple *, Tuple *);

namespace PpSsaFoldMemOpEqNS {

bool MatchPattern1(Tuple *, Tuple *, Tuple *&);
bool MatchPattern2(Tuple *, Tuple *, Tuple *&);
bool MatchPattern3(Tuple *, Tuple *);

static Tuple *__fastcall noopCB(Tuple *a, Tuple *b, Tuple *c) { (void)b; (void)c; return a; }

// Recognise a store/load pair whose destination can be folded into the store.
// @ 0x10185610 open other: reconstructed body is ~166 bytes shorter than the original, with a different prologue and rewrite sequence
bool __fastcall PpSsaFoldMemOpEq(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    unsigned char kind = src->kind;
    if (!((1u << (kind & 31)) & 0x66))
        return false;
    if (kind != 1)
        return false;
    SsaRegister *reg = src->reg;
    if (!reg || reg->kind != 1)
        return false;
    if (RegAttrib[reg->number] & 4)
        return false;
    if (!src->prev)
        return false;
    if (Tuple::QuerySideEffectHelper(t, 1))
        return false;
    if (t->dst->opcode == 0x504)
        return false;

    Tuple *prev = src->prev;
    Tuple *op = prev->prev;
    unsigned opcode = op->opcode;
    if (!opcode || opcode >= 0x4f5)
        return false;
    if ((unsigned)(Opcode_dope[opcode] & 0x40) == 0)
        return false;

    if (tls_114cc[prev->field_14 >> 2].count != 1)
        return false;

    bool flag = false;
    Tuple *other = 0;
    if (opcode > 0xf7) {
        if (opcode < 0x16c)
            return false;
        if (opcode != 0x29e && opcode != 0x2b5 && opcode > 0x16d)
            return false;
    } else if (opcode != 0xf7 && opcode != 3 && opcode != 0x75) {
        if (opcode != 0xa)
            return false;
        if (!MatchPattern1(op, t, other) && !MatchPattern2(op, t, other)) {
            if (!MatchPattern3(op, t))
                return false;
            flag = true;
        }
    }

    if ((unsigned)(Opcode_dope[op->opcode] & 0x1000) != 0) {
        if (op->field_2c != t->field_2c)
            return false;
        if (!PpCanPropagateBackward(t->dst, t, op, op->next, noopCB))
            return false;
        if (other) {
            if (!PpCanPropagateForward(other->src, other))
                return false;
            if (other->src->opcode == 0x504)
                return false;
        }

        unsigned short opsize = (unsigned short)op->type & 0xfff;
        unsigned short dstsize = (unsigned short)t->dst->type & 0xfff;
        unsigned sz = 4;
        if (opsize > dstsize) {
            if (!flag) {
                Tuple *second = op->src->next;
                if (second && second->kind != 1) {
                    if (other) {
                        Tuple *other2 = other->src;
                        SsaRemoveAllUses(op);
                        SsaRemoveAllUses(t);
                        if (other)
                            SsaRemoveAllUses(other);
                        if (!flag) {
                            if (other) {
                                UnlinkSrc(other, other2);
                                ReplaceSrc(op, op->src, other2);
                                Remove(other, 0);
                            }
                            Tuple *d = t->dst;
                            unsigned char dk = d->kind;
                            if (((1u << (dk & 31)) & 6) == 0) {
                                if (((1u << (dk & 31)) & 0x60) != 0 && dk != 1) {
                                    if (d->prev)
                                        ReplaceDst(t, d->src, d->src);
                                }
                            }
                            unsigned short a = ((Tuple *)d->field_28)->type;
                            unsigned short b = op->type;
                            if ((a ^ b) & 0xfff) {
                                unsigned short nv = (a & 0xfff);
                                op->type = (unsigned short)(b ^ (b ^ (b & 0xfff)));
                                (void)nv;
                            }
                            Tuple *osrc = op->src;
                            unsigned oldtype = op->type;
                            if (osrc->next) {
                                Tuple *leaf = osrc->next;
                                if (leaf->kind != 1) {
                                    SzoRetypeLeaf((int)op->field_2c, leaf, 0);
                                    SsaAddAllUses(op);
                                    *out = op->prev;
                                    return true;
                                }
                            }
                            (void)oldtype;
                        }
                    }
                }
            }
        }
    }
    return false;
}

}
