// Merging simple counts into the accumulated count records.
struct tagPGDSIMPLECOUNTRECORD {
    unsigned long low;
    unsigned long high;
};

union tagPGDVALUECOUNTRECORD {
    tagPGDVALUECOUNTRECORD *next;
};

// @ 0x10219150 exact
void __fastcall PogoPrepMergeSimpleProbes(unsigned short count,
                                         tagPGDSIMPLECOUNTRECORD *src,
                                         tagPGDSIMPLECOUNTRECORD *dst,
                                         tagPGDVALUECOUNTRECORD **values,
                                         tagPGDVALUECOUNTRECORD **valuesEnd)
{
    while (count) {
        unsigned __int64 v = *(unsigned __int64 *)dst;
        count -= 1;
        *(unsigned __int64 *)src += v;
        src++;
        dst++;
    }
    *values = (tagPGDVALUECOUNTRECORD *)src;
    *valuesEnd = (tagPGDVALUECOUNTRECORD *)dst;
}
