// Find a candidate whose region overlaps and whose bit vector contains the point.
struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);

struct tagSYM {
    unsigned short bits;                            // 0x0
    char pad_2[0xa];
    tagSYM *field_c;                                // 0xc
    tagSYM *next;                                   // 0x10
    char pad_14[0xc];
    void *field_20;                                 // 0x20
    unsigned start;                                 // 0x24
    unsigned length;                                // 0x28
};

// @ 0x100c6680 open layout: the original shares the loop's null test between entry and back-edge and compares list/candidate as cmp edi,esi; the build uses a separate top test and the opposite operand order
tagSYM *NColDesiredReg(tagSYM *list, unsigned value, tagBV *bv)
{
    tagSYM *s = list->field_c;
    if (!s)
        return 0;
    do {
        if ((s->bits & 0xfff) == value && s != list &&
            (int)list->length < (int)(s->start + s->length) &&
            (int)s->length < (int)(list->start + list->length) &&
            SbvTestBit(bv, (unsigned long)(size_t)s->field_20))
            return s;
        s = s->next;
    } while (s);
    return 0;
}
