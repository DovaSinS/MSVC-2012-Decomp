// The flags of the symbols at an address whose ranges lie inside a symbol's range. (symbits.cpp has the function
// open: with unsigned fields and the two tests in one condition the build rotates the loop. With signed fields
// and the shortcut of its own, the build has the original's blocks and proves with its block order.)

// What the function reads of a symbol.
struct tagSYM {
    char pad_0[0xc];
    tagSYM *field_c;                                // the first of the symbols at this address, this one included
    int field_10;                                   // the next of them
    char pad_14[0x24 - 0x14];
    int field_24;                                   // where its range starts
    int field_28;                                   // where its range ends
    char pad_2c[0x3c - 0x2c];
    int field_3c;                                   // its flags
};

// The flags of the symbols at `sym`'s address whose range overlaps `sym`'s, `sym`'s own flags included.
// @ 0x1017a780 forced 0,6,1,2,3,5,4,7
unsigned NColDdsGetSymBits(tagSYM *sym)
{
    unsigned bits = 0;
    for (tagSYM *s = sym->field_c; s; s = (tagSYM *)s->field_10) {
        if (s == sym || (s->field_28 < sym->field_24 + sym->field_28 &&
                         sym->field_28 < s->field_24 + s->field_28))
            bits |= (unsigned)s->field_3c;
    }
    return bits;
}
