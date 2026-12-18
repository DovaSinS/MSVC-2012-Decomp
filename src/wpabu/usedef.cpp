class Tuple;
struct tagSYM {
    char field_0[0x38];
    Tuple *def;
    Tuple *use;
    int field_40;
    unsigned char manyDefs : 1;
    unsigned char manyUses : 1;
};

// Remembers the only definition of a symbol; a second one clears it for good.
// @ 0x10099810 forced 0,1,2,4,3
void WpaBUAddDef(tagSYM *sym, Tuple *def)
{
    if (!sym->manyDefs) {
        if (!sym->def) {
            sym->def = def;
        } else {
            sym->def = 0;
            sym->manyDefs = 1;
        }
    }
}

// Remembers the only use of a symbol; a second one clears it for good.
// @ 0x1009b680 forced 0,1,2,4,3
void WpaBUAddUse(tagSYM *sym, Tuple *use)
{
    if (!sym->manyUses) {
        if (!sym->use) {
            sym->use = use;
        } else {
            sym->use = 0;
            sym->manyUses = 1;
        }
    }
}
