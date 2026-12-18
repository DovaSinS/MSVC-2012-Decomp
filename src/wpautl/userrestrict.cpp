struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[0xa];
    unsigned char flags_3f;
};
struct tagSYM {
    int type;
    tagSYMBOL *symbol;
    char field_8[3];
    unsigned char flags_b;
    tagSYM *root;
};

// 1 for a parameter that is declared __restrict.
// @ 0x1010dab0 open layout: the plain build drops an xor ecx, ecx where one block falls into the next; byte-exact with the block order 0,1,2,3,4,6,7,5,8 forced
int WpaSymIsUserRestrict(tagSYM *sym)
{
    sym = sym->root;
    if (!sym->root->symbol || !(sym->flags_b & 0x20))
        return 0;
    tagSYMBOL *symbol = sym->symbol;
    return symbol && symbol->kind == 1 && (symbol->flags_3f & 1);
}
