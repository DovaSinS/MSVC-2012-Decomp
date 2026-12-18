// The value-count record keeps a tagged pointer: bit 0 marks that the record was read.
struct tagPGDVALUEDATARECORD;

union tagPGDVALUECOUNTRECORD {
    tagPGDVALUEDATARECORD *record;
};

struct tagPGDVALUEDATARECORD {
    int value;
    int field_4;
    int field_8;
};

// @ 0x10219fe0 exact
tagPGDVALUEDATARECORD *__fastcall PogoPrepReadValueCountAux(tagPGDVALUECOUNTRECORD *count, unsigned int *out)
{
    tagPGDVALUEDATARECORD *data = (tagPGDVALUEDATARECORD *)((unsigned)count->record & ~1u);
    count->record = (tagPGDVALUEDATARECORD *)((unsigned)data | 1u);
    *out = (unsigned int)data->value;
    return (tagPGDVALUEDATARECORD *)&data->field_8;
}
