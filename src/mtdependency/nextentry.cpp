struct tagSYMBOL {
    char field_0[0x5c];
    unsigned char flags_5c;
    char field_5d[0x23];
    tagSYMBOL *nextEntry;
};
class MTDependencyGraph {
    static tagSYMBOL *FindNextEntryMarkedForInstantiation(tagSYMBOL *sym);
};

// The next entry, from `sym` on, that is marked for instantiation.
// @ 0x100f29e0 forced 0,3,1,4,2
tagSYMBOL *MTDependencyGraph::FindNextEntryMarkedForInstantiation(tagSYMBOL *sym)
{
    while (sym && !(sym->flags_5c & 0x20))
        sym = sym->nextEntry;
    return sym;
}
