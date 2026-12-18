struct tagSYM {
    unsigned char field_0[10];
    unsigned char flags;
};

struct tagSYMWALKDATA {
    tagSYM **slot;
};

// @ 0x100909f0 exact
void SymMarkVisited(tagSYMWALKDATA *walk)
{
    (*walk->slot)->flags |= 2;
}
