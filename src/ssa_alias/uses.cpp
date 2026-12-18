// Adding and removing the use lists that point at an instruction's operand slots.
#include "ssa.h"

// @ 0x1007b6e0 open schedule: the original walks the operand list through the `next` field, the build uses a plain array
void SsaRemoveAllUses(Tuple *t)
{
    for (Tuple **slot = &t->src; *slot; slot = &(*slot)->next) {
        Tuple *operand = *slot;
        unsigned char kind = operand->kind;
        if (((1u << kind) & 6) == 0) {
            if (((1u << kind) & 0x60) == 0)
                continue;
        }
        if (kind == 1) {
            Tuple *sym = (Tuple *)operand->field_28;
            if (!sym || sym->kind != kind)
                continue;
            if (RegAttrib[((tagSYM *)sym->field_28)->field_20 * 4] & 4)
                continue;
        }
        if (!operand->prev)
            continue;
        int def = operand->prev->field_14;
        if ((unsigned)(def & ~3) == 0)
            continue;
        SsaDefUses *du = &tls_114cc[def >> 2];
        unsigned i = 0;
        while ((void *)du->list[i].use != (void *)slot)
            ++i;
        unsigned remaining = du->count - i - 1;
        memmove(&du->list[i], &du->list[i + 1], remaining * sizeof(SsaUse));
        --du->count;
    }
}

// @ 0x100797e0 open layout: the growth path of the use list is placed out of line in the original
void SsaAddAllUses(Tuple *t)
{
    for (Tuple **slot = &t->src; *slot; slot = &(*slot)->next) {
        Tuple *operand = *slot;
        unsigned char kind = operand->kind;
        if (((1u << kind) & 6) == 0) {
            if (((1u << kind) & 0x60) == 0)
                continue;
        }
        if (kind == 1) {
            Tuple *sym = (Tuple *)operand->field_28;
            if (!sym || sym->kind != kind)
                continue;
            if (RegAttrib[((tagSYM *)sym->field_28)->field_20 * 4] & 4)
                continue;
        }
        int def = operand->prev->field_14;
        SsaDefUses *du = &tls_114cc[def >> 2];
        if (du->count == du->capacity) {
            unsigned newcap = du->count * 2;
            SsaUse *list = (SsaUse *)getmem(MEMPOOL_1a, newcap * sizeof(SsaUse));
            memcpy(list, du->list, du->count * sizeof(SsaUse));
            du->list = list;
            du->capacity = newcap;
        }
        du->list[du->count].use = (Tuple *)slot;
        du->list[du->count].sym = t;
        ++du->count;
    }
}
