#include "ssa.h"

struct SsaDefUses { unsigned count; unsigned capacity; void *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];
extern unsigned char Opcode_dope[];

int __fastcall MscIsTupCopy(Tuple *);
int __fastcall PpSsaDefInRange(Tuple *, Tuple *);
int __fastcall PpCanPropagateForward(Tuple *, Tuple *);
unsigned __fastcall MapOpcode(unsigned);
void __fastcall PpSsaTupAppendSrc(Tuple *, Tuple *);
void __fastcall PpSsaTupRemoveSrc(Tuple *, Tuple *);

// Turn an integer extract feeding a store into a direct store of the source.
// @ 0x1019dfa0 open layout: the original keeps the def-use list walk and the MapOpcode rewrite in cold blocks; the build leaves them inline
int __fastcall PpSsaIntExtractToStore(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (src->kind != 1 || !src->reg)
        return 0;
    unsigned reg = src->reg->number;
    if (reg <= 0x7f) {
        if (reg < 0x90)
            return 0;
        if (reg > 0x15f)
            return 0;
    }
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    unsigned char k = dst->kind;
    if (((1u << k) & 6) == 0)
        return 0;
    if (k == 1) {
        if (!dst->reg || dst->reg->kind != 1)
            return 0;
        if (RegAttrib[dst->reg->number] & 4)
            return 0;
        if (!dst->prev)
            return 0;
    }
    if (((dst->type >> 12) & 0x1f) < 4)
        return 0;
    unsigned id = dst->field_14 >> 2;
    SsaDefUses *du = &tls_114cc[id];
    if (!du || du->count != 1)
        return 0;
    Tuple *def = ((Tuple **)du->list)[0];
    if (!MscIsTupCopy(def))
        return 0;
    Tuple *leaf = ((Tuple **)du->list)[1];
    if (def->src != leaf->src)
        return 0;
    if (dst->field_34->kind != 6)
        return 0;
    if (PpSsaDefInRange(t->next, dst))
        return 0;
    if (!PpCanPropagateForward(t, dst))
        return 0;
    unsigned op = t->opcode;
    if (op == 0x328 || op == 0x13e || op == 0x151) {
        if ((dst->field_34->type & 0xfff) != 8)
            return 0;
    } else if ((Opcode_dope[op] & 0x4000000) == 0) {
        return 0;
    }
    *out = dst->next;
    PpSsaTupAppendSrc(t, dst->next);
    if (dst->src->next == 0)
        PpSsaTupRemoveSrc(t, dst);
    t->opcode = MapOpcode(op);
    return 1;
}
