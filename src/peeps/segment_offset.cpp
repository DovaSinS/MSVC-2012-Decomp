// Splitting an address instruction into a segment/offset pair.
#include "peeps.h"

// @ 0x10080950 open layout: the two long transform paths share a cold block in the original; the plain build lays
// them out separately and disagrees on a few of the spill slots.
void __fastcall PpCreateSegOff(Tuple *t)
{
    if (t->opcode != 0x13b)
        return;

    Tuple *s = (Tuple *)t->src;
    if (s->kind == 6) {
        if (s->opcode != 0x4fe || s->field_38)
            return;
        Tuple *base = (Tuple *)s->src;
        tagSYM *symtup = (tagSYM *)base->sym;
        tagSYM *sym = symtup->field_c;
        if (!sym || sym->byte_8 != 3)
            return;
        if (sym->field_44 != 1 || sym->field_40 != 1)
            return;
        Tuple *u = t->prev;
        if (u->opcode != 0x13b)
            return;
        Tuple *udst = (Tuple *)u->dst;
        if (((Tuple *)udst->sym)->kind != 1)
            return;
        if (((Tuple *)udst->sym)->sym != sym)
            return;
        Tuple *usrc = (Tuple *)u->src;
        if (((Tuple *)usrc->sym)->kind != 7)
            return;

        Tuple *dst = (Tuple *)t->dst;
        tagSYM *d = (tagSYM *)dst->sym;
        tagSYM *dt = d->field_c;
        unsigned char dk = dt ? dt->byte_8 : 0;
        if (dk == 1) {
            if (d->field_28 || dt->field_20 != 1)
                return;
        } else if (dk != 3) {
            return;
        }
        if (dk == 3 && (dt->field_44 != 1 || dt->field_40 != 1))
            return;
        Tuple *first = (Tuple *)t->src->next;
        if (!(first->flags & 1))
            return;
        Tuple *found = (Tuple *)FindSrcSym(first, 0);
        if (!found)
            return;

        base->flags &= ~0x80;
        RemoveSrc(base, base->src);
        Tuple *app = (Tuple *)AppendSrc(base, u->src, 0);
        s->src = app;
        app->flags |= 0x80;
        s->opcode = (int)MapOpcode(0x504);
        Remove(u);

        found->reg = (tagSYM *)RegGetSubReg(0, (void *)found->type.bits, 0, 0);
        d->field_28 = (int)RegGetSubReg(0, (void *)d->field_24, 0, 0);
        return;
    }

    Tuple *d = (Tuple *)t->dst;
    if (d->kind == 6) {
        if (d->opcode != 0x4fe || d->field_38)
            return;
        Tuple *base = (Tuple *)d->src;
        tagSYM *sym = ((tagSYM *)base->sym)->field_c;
        if (!sym || sym->byte_8 != 3 || sym->field_44 != 1 || sym->field_40 != 1)
            return;
        Tuple *inner = (Tuple *)sym->field_38;
        if (!inner || inner->opcode != 0x13b)
            return;
        Tuple *idst = (Tuple *)inner->dst;
        if (((Tuple *)idst->sym)->sym != sym)
            return;
        Tuple *isrc = (Tuple *)inner->src;
        if (((Tuple *)isrc->sym)->kind != 7)
            return;

        FindSrcSym((Tuple *)t->src->next, 0);
        TupleType vt = d->type;
        Tuple *reg = (Tuple *)LoMakeTmpVarReg(vt);
        Tuple *ea = (Tuple *)MakeEa(0x4fe, vt, 0, 0, 0, 0);
        Tuple *un = (Tuple *)MakeUnary(0x13b, vt, ea, reg, Tuple::InsertBefore, t);
        ((tagSYM *)reg->sym)->field_38 = un;
        ((tagSYM *)reg->sym)->field_3c = (tagSYM *)t;
        if (ReadsVolatile(t))
            un = (Tuple *)Volatilize(un, 0);
        ReplaceSrcVolatile(t, t->src, un, (void *)1, 0, 0);
        ReplaceSrc(t, t->src, un, 0);
        t->dst = reg;
        ((tagSYM *)reg->sym)->field_40 = 1;
        ((tagSYM *)reg->sym)->field_44 = 1;
        ((tagSYM *)reg->sym)->field_38 = un;
        ((tagSYM *)reg->sym)->field_3c = (tagSYM *)t;
        PpEliminateMoves(reg);
    }
}
