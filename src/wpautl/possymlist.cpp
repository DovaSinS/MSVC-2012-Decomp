struct tagSYM;
struct tagPOSSYMLIST {
    tagPOSSYMLIST *next;
    tagSYM *sym;
    unsigned char pos;
};
char *getmem(unsigned pool, unsigned size);

// Puts a symbol and its parameter position in front of a list.
// @ 0x101b2fe0 exact
tagPOSSYMLIST *WpaAddSymToPosSymList(tagPOSSYMLIST *list, tagSYM *sym, unsigned char pos, int)
{
    tagPOSSYMLIST *entry = (tagPOSSYMLIST *)getmem(8, sizeof(tagPOSSYMLIST));
    entry->next = list;
    entry->sym = sym;
    entry->pos = pos;
    return entry;
}
