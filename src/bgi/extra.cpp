// Additional bgi.obj helpers.
#include "fleet/bgi_s028.h"

// @ 0x101c86e0 open other: block layout differs (compiler merges the two zero-return blocks)
int IsBetween(Tuple *a, Tuple *b, Tuple *c)
{
    if (b->prev == c->prev)
        return 0;
    if (b->prev == a)
        return 1;
    else
        return 0;
}

// @ 0x101c88b0 open regalloc: original caches kind in AL and 0x100 in ESI across the two checks
int IsVolatileAddr(Tuple *t)
{
    if (t->kind != 6)
        return 0;
    if (t->src && (t->src->field_1c & 0x100))
        return 1;
    if (t->kind != 6)
        return 0;
    if (t->dst && (t->dst->field_1c & 0x100))
        return 1;
    return 0;
}

// @ 0x101c7430 open other: ECX survives ShouldInsertGuard/SSGetBESym calls
void InsertGuardAfter(tagSYMBOL *sym, int)
{
    if (!ShouldInsertGuard(sym))
        return;
    tagSYM *info = SSGetBESym(sym);
    int off = sym->field_18 + info->field_24;
    unsigned pad = ((off + 15) & ~15) - off;
    if (pad >= 8)
        return;
    allotemp(8, 16);
}

// @ 0x101c4010 open other: register allocation (ESI vs EDI for sym and alignment)
void BGIAllocateUnsafeLocal(tagSYMBOL *sym)
{
    tagSYM *info = SSGetBESym(sym);
    int size = info->sym->field_24;
    sym->flags |= 0x800;
    int align = 1 << (sym->field_40 >> 4);
    long t = allotemp(size, align);
    sym->field_18 = (int)t;
    InsertGuardAfter(sym, align);
}

// @ 0x101c8740 open other: original has a larger branch structure with two separate zero-exit blocks
int IsInstructionList(tagFUNC *func, Tuple *t)
{
    (void)func;
    int r = 0;
    if (t->opcode == 0x579) {
        if (*(int *)((char *)((tagSYM *)t->field_3c)->field_4 + 0x34) == 0) {
            if (t->kind == 0x15) {
                if (t->opcode == 0x555)
                    return 0;
            } else if (t->opcode != 0x58d) {
                return 0;
            }
        }
    }
    if (t->opcode == 0x58d)
        r = 1;
    return r;
}
