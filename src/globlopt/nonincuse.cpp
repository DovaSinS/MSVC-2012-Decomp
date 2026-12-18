// Whether a symbol has a use that is not a plain induction-variable increment.
struct tagSYM;

struct UseNode {
    UseNode *next;                                 // 0
    tagSYM *sym;                                   // 4
};

struct tagSYM {
    char pad_0[0x25];
    unsigned char field_25;                        // 0x25
    char pad_26[0x3a];
    UseNode *uses;                                 // 0x60
};

// @ 0x10159680 forced 0,3,4,6,7,1,2,5
int __fastcall LoptHasNonIncUse(tagSYM *sym)
{
    for (UseNode *p = sym->uses; p; p = p->next)
        if (p->sym->field_25 != 4)
            return 1;
    return 0;
}
