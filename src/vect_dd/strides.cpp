#include "vect.h"

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};
struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[0xe];
    Tuple *definition;
};

class DataDependence {
    static Tuple *DD_StrictSecondaryStrideFromPhi(Tuple *);
    static bool DD_SecondaryIVInializedProperly(Tuple *, Tuple *);
    static unsigned char DD_CollectConstant(Coefficient *, Tuple *, Tuple *);
};

// @ 0x101a1090 open 97% schedule: loads the definition before testing it instead of comparing the member to zero first
Tuple *DataDependence::DD_StrictSecondaryStrideFromPhi(Tuple *phi)
{
    for (Tuple *input = phi->src; input; input = input->next) {
        if (!input->ud_link)
            continue;
        Tuple *def = input->ud_link->prev;
        if (!def || def->opcode != 0x510)
            continue;
        Tuple *src = def->src;
        if (!((1u << src->kind) & 6) || !src->sym->definition)
            continue;
        Tuple *update = src->sym->definition;
        if (update->opcode == 0x52c)
            for (Tuple *operand = update->src; operand; operand = operand->next)
                if (operand->kind == 7)
                    return operand;
    }
    return 0;
}

// @ 0x10165c60 open 88% frame: omits the ebp frame and spare word and tests both kind masks in al
bool DataDependence::DD_SecondaryIVInializedProperly(Tuple *phi, Tuple *loop)
{
    if (!((1u << phi->type.BaseType()) & 0x1e))
        return false;
    Tuple *dst = phi->dst;
    if (((1u << dst->kind) & 6) && dst->sym->definition)
        return false;
    if (dst->sym->flags & 2)
        return false;
    for (Tuple *src = phi->src; src; src = src->next) {
        if (!src->ud_link)
            continue;
        Tuple *def = src->ud_link->prev;
        if (def->kind == 0x17)
            return true;
        Tuple *marker = Tuple::FindPrevOpcode(def, 0x591);
        if (((tagBLOCK *)marker->field_28)->loop != loop)
            return true;
    }
    return false;
}

struct IntegerLeaf {
    char field_0[0x28];
    unsigned __int64 value;
};

// @ 0x101aa9b0 forced 0,4,5,9,10,11,14,15,1,2,3,12,13,6,8,7
unsigned char DataDependence::DD_CollectConstant(Coefficient *coeff, Tuple *expr, Tuple *value)
{
    bool positive = expr->opcode == 0x52c || (expr->opcode == 0x52d && value == expr->src);
    if (expr->opcode == 0x52e) {
        if (coeff->factor)
            return 0;
        coeff->factor = value;
    } else if (positive) {
        if (coeff->addend)
            return 0;
        coeff->addend = value;
    } else {
        if (coeff->addend)
            return 0;
        coeff->addend = Tuple::MakeIntConst(value->type, -((IntegerLeaf *)value)->value);
    }
    return 1;
}
