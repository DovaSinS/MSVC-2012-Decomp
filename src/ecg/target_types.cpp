#include "call_types.h"
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
tagSYMBOL *ModSymLook(unsigned long, tagMOD *);
namespace TypeSystem {
tagRICHTYPE *EnclosingAggregateTypeOfFunction(tagRICHTYPE *);
}
int IsConstructor(tagSYMBOL *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x100fccd0 open 73% frame: the enclosing-type lookup becomes a tail call without an ebp frame; padding alone does not restore the call
tagRICHTYPE *ClassOf(tagSYMBOL *sym)
{
    tagRICHTYPE *type = sym->type;
    if (!type)
        return 0;
    bool external = sym->linkage.external;
    if (external) {
        tagCALLGRAPHNODE *node = sym->node;
        if (!node) {
            unsigned long id = sym->id;
            if (id < L2Key.value) {
                tagSYMBOL *local = ModSymLook(sym->key, sym->module);
                if (local)
                    node = local->node;
            }
        }
        if (node && (node->flags & 8))
            type = node->target->type;
    }
    return TypeSystem::EnclosingAggregateTypeOfFunction(type);
}

// @ 0x100fcc70 forced 0,1,2,3,8,9,4,5,6,7; frame align pad
tagRICHTYPE *ECGIsBaseClassConstructorVftableCandidate(tagSYMBOL *sym, tagBV *excluded)
{
    if ((sym->node->flags & 8) || !sym->type || sym->type->kind != 6 || !IsConstructor(sym))
        return 0;
    tagRICHTYPE *type = ClassOf(sym);
    if (!type->vftable || (excluded && SbvTestBit(excluded, type->id)))
        return 0;
    return type;
}

// @ 0x101a97f0 forced 0,1,3,7,8,9,11,12,2,10,13,14/4,5,6
tagRICHTYPE *ECGGetIndirectCallTargetType(Tuple *call)
{
    Tuple *target = call->src;
    if ((1u << target->kind) & 6) {
        Tuple *def = target->sym->definition;
        if (def)
            target = def->src;
    }
    tagRICHTYPE *type = target->type;
    if (!type && target->kind == 2) {
        tagSYMBOL *symbol = target->sym->binding->symbol;
        if (symbol)
            type = symbol->type;
    }
    if (!type || type->kind != 7 || !type->pointee)
        return 0;
    type = type->pointee;
    while (type->kind == 5)
        type = type->base;
    return type;
}
