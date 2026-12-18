// Round the register numbers in a symbol list to a cache-friendly boundary.
struct tagSYMLIST;
struct DcSym {
    char gap_1c[0x1c];
    int regno;                                      // +0x1c
    char gap_36[0x36 - 0x20];
    unsigned char flags;                            // +0x36
};
struct DcEntry {
    char gap_4[4];
    DcSym *sym;                                     // +4
};
struct DcList {
    DcEntry *entry;                                 // +0
    DcSym *first;                                   // +4
};

// @ 0x10191030 open other: the modulo/sign-correction sequence and the list walk are not reproduced byte-for-byte
void __fastcall data_cache_opt(tagSYMLIST *list)
{
    DcList *l = (DcList *)list;
    if (!l)
        return;
    if (!(l->first->flags & 0x20))
        return;
    int pad = 0x40;
    DcEntry *e = l->entry;
    while (e) {
        DcSym *s = e->sym;
        int v = s->regno;
        int rem = v % 0x10000;
        int half = (rem - (rem < 0 ? -1 : 0)) >> 1;
        if (half / pad == 0 && v >= 0x8000)
            s->regno = v - half + pad;
        e = (DcEntry *)e->sym;
    }
}
