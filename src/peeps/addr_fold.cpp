// Folding an address computation into a memory reference.
#include "peeps.h"

extern int SymExtractOpcode[];

// @ 0x10080760 open layout: the original moves a rare failure path into the cold area; the plain build leaves it in
// the hot block order, which changes both the branch polarity and the register assignment.
int __fastcall PpAddrFold(Tuple *t)
{
    if (t->opcode == 0x13b) {
        Tuple *src = (Tuple *)t->src;
        if (src->kind != 3)
            return 0;
    } else if (t->opcode != 0x114) {
        return 0;
    }

    Tuple *dst = (Tuple *)t->dst;
    if (dst->kind != 1 || dst->reg)
        return 0;
    tagSYM *sym = (tagSYM *)dst->sym;
    if (sym->byte_8 != 3 || !sym->field_c || sym->field_c->field_10)
        return 0;
    int count = sym->field_44;
    if (!count || sym->field_40 != 1)
        return 0;

    Tuple *use = (Tuple *)sym->field_3c;
    if (!use)
        return 0;
    Tuple *newsym = 0;
    while (use) {
        if (!(use->flags & 1))
            break;
        Tuple *found = (Tuple *)FindSrcSym(use, sym);
        if (!found)
            return 0;
        if (count-- <= 0)
            return 0;
        if (!(((Tuple *)found)->flags & 0x80))
            return 0;
        Tuple *mem = (Tuple *)FindMemRef(use, found, 0);
        if (!mem || mem->kind != 6 || mem->opcode != 0x4fe || mem->field_2c || mem->field_38 < 0)
            return 0;

        tagSYM *equiv = (tagSYM *)SymMakeEquiv(mem->sym, mem->type, mem->field_38, (void *)mem->field_28);
        unsigned long op = (unsigned long)SymExtractOpcode[((tagSYM *)mem->sym)->byte_8];
        newsym = (Tuple *)MakeSym(op, mem->type, equiv);
        if (((tagSYM *)newsym->sym)->field_1c & 0x100)
            ((tagSYM *)newsym->sym)->field_1c |= 0x100;
        ReplaceSrc(use, found, newsym, 0);
        use = (Tuple *)use->next;
    }

    if (newsym)
        ReplaceDst(t, t->dst, newsym, 0);
    Remove(t);
    return 1;
}
