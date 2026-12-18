struct tagSYM {
    char field_0[0xc];
    tagSYM *field_c;
    tagSYM *nextEquiv;
};

// Links `sym` into the chain of equivalent symbols of `root`, behind `after`.
// @ 0x101b2c70 exact
void SymInsertEquivAt(tagSYM *root, tagSYM *after, tagSYM *sym)
{
    sym->field_c = root;
    sym->nextEquiv = after->nextEquiv;
    after->nextEquiv = sym;
}
