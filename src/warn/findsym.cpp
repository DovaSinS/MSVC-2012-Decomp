struct tagSYM;
struct WRNSYMLIST {
    WRNSYMLIST *next;
    tagSYM *sym;
};

// The list entry of a symbol, or 0.
// @ 0x10104f50 forced 0,3,4,1,2
WRNSYMLIST *WrnFindOnSymList(WRNSYMLIST *list, tagSYM *sym)
{
    while (list && list->sym != sym)
        list = list->next;
    return list;
}
