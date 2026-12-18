// PGO inlining analysis.
#include "fleet/pogoinline_s056.h"

// @ 0x10210a40 exact
int PogoInlineGetParamNumber(Tuple *a, Tuple *b, tagSYM *s)
{
    return PogoInlineGetSymParamNumber(a, (tagSYM *)b->field_24, s);
}

// @ 0x10210a50 exact
int PogoInlineGetSymParamNumber(Tuple *a, tagSYM *b, tagSYM *s)
{
    tagSYM *arg = s;
    if (arg != 0) {
        if (b->field_c() == (void *)arg)
            return 0;
        return Tuple::GetParameterNumberFromSym(a, b);
    }
    return Tuple::GetParameterNumberFromSym(a, b) - 1;
}

// @ 0x1020fb50 open    schedule: /O1 turns the boolean result of SbvAnyCommon into setne/mov instead of the original's xor/inc branch
int PogoInlineCantDirectSubstParams(tagPOGODATASET *ds, tagBV *bv)
{
    if (bv == 0 || ds->field_48 == 0)
        return 0;
    if (SbvAnyCommon(ds->field_48, bv))
        return 1;
    return 0;
}

// @ 0x10210eb0 exact
int PogoInlineOverhead(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b)
{
    int esi = 0;
    if (a) {
        tagPGD *pgd = a->pgd;
        esi = pgd->field_44 + pgd->field_40;
    }
    if (b)
        esi += b->field_d3;
    return esi;
}

// @ 0x10210d30 exact
void PogoInlineMarkPtInlSuccs(tagBLOCK *b)
{
    tagBLOCK *p = (tagBLOCK *)b->succ_list;
    for (; p; p = p->next0) {
        tagBLOCK *succ = (tagBLOCK *)p->succ_list;
        if (!(succ->get_flags() & 1)) {
            succ->set_flags(succ->get_flags() | 1);
            PogoInlineMarkPtInlSuccs(succ);
        }
    }
}
