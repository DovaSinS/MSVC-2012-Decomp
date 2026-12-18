struct tagSYM {
    unsigned size12 : 12;
    unsigned base : 5;
    unsigned rest : 15;
    char field_4[8];
    tagSYM *root;
    tagSYM *nextEquiv;
    char field_14[0x10];
    int size;
    int offset;
};

// The part of a register with this size and offset, or 0.
// @ 0x101b0ff0 forced 0,1,2,5,6,8,3,4,7,9
tagSYM *RegGetSubRegIfCan(tagSYM *reg, int size, int offset)
{
    for (tagSYM *s = reg->root; s; s = s->nextEquiv)
        if (size == s->size && offset == s->offset && s->base == reg->base)
            return s;
    return 0;
}
