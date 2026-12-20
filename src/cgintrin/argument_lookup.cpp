#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    char field_9[15];
    Tuple *definition;
    char field_1c[20];
    unsigned char alignment;
};
int ItfPartialInterfSymLeaf(tagSYM *, Tuple *);
Tuple *LoDoAlignedLoad(Tuple *, Tuple *, unsigned);

// @ 0x10150d30 open 89% frame: padding alone leaves a frameless scan with ebx and edi saved before the constant test
Tuple *CgiGetConstArg(Tuple *instr, Tuple *arg)
{
    if ((1u << arg->kind) & 0x180)
        return arg;
    if (arg->kind == KIND_REG) {
        tagSYM *sym = arg->sym;
        while ((instr = instr->prev) != 0) {
            if (instr->kind == KIND_BLOCK)
                return 0;
            if (!(instr->flags & TUPLE_IS_INSTR))
                continue;
            if (Tuple::FindDstSym(instr, sym))
                break;
            for (Tuple *dst = instr->dst; dst; dst = dst->next)
                if (ItfPartialInterfSymLeaf(sym, dst))
                    return 0;
        }
        while (instr && instr->opcode == 0x510) {
            Tuple *src = instr->src;
            if ((1u << src->kind) & 0x180)
                return src;
            if (!((1u << src->kind) & 6))
                break;
            instr = src->sym->definition;
        }
    }
    return 0;
}

// @ 0x1014ff00 forced 0,1,4,9,2,3,6,7,5/8; frame align pad; order 4 5 < 4; speed off
Tuple *CgiEnsureAlignedArg(Tuple *instr, Tuple *arg)
{
    unsigned char alignment;
    if (arg->kind == 2 || (arg->kind == KIND_REG && arg->reg && arg->reg->storage == 2)) {
        alignment = arg->sym->alignment;
        if (!alignment)
            return arg;
    } else if (arg->kind == 6) {
        alignment = (unsigned char)arg->field_3c;
    } else {
        return arg;
    }
    unsigned bytes = (unsigned)(1ui64 << (unsigned char)(alignment - 1));
    if (bytes < (*(unsigned short *)&arg->type & 0xfffu))
        arg = LoDoAlignedLoad(instr, arg, bytes);
    return arg;
}
